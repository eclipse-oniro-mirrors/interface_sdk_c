#!/usr/bin/env python3
# Copyright (c) 2026 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import os
import shutil
import sys

def find_lib(out_dir, name):
    """Find a library by name in standard build output locations.

    Search order:
      1. out_dir root  -- CAPI stub libs, libjsi.so, libace_native_engine.so
         (outputs of `lite_library(... shared_library)`)
      2. out_dir/sysroot/usr/lib/<triple>/<musl_subdir>/  -- musl libc.so,
         crt objects, libm/libpthread/etc. Walks the sysroot lib tree to
         avoid hardcoding the triple (arm-linux-ohos) and musl ABI subdir
         (a7_softfp_neon-vfpv4), which vary by board/toolchain.
    Returns absolute path or None.
    """
    # 1. out_dir root
    src = os.path.join(out_dir, name)
    if os.path.isfile(src):
        return src
    # LiteOS-M static archives are emitted below out_dir/libs.
    src = os.path.join(out_dir, "libs", name)
    if os.path.isfile(src):
        return src
    # 2. musl product sysroot (small system only)
    sysroot_lib = os.path.join(out_dir, "sysroot", "usr", "lib")
    if os.path.isdir(sysroot_lib):
        for root, _dirs, files in os.walk(sysroot_lib):
            if name in files:
                return os.path.join(root, name)
    return None

def main():
    out_dir = sys.argv[1]
    lib_names = sys.argv[2:]

    lib_dst = os.path.join(out_dir, "sysroot_lite", "lib")
    os.makedirs(lib_dst, exist_ok=True)

    count = 0
    missing = []
    for name in lib_names:
        src = find_lib(out_dir, name)
        if src is not None:
            shutil.copy2(src, os.path.join(lib_dst, name))
            count += 1
        else:
            missing.append(name)

    if missing:
        raise FileNotFoundError(
            "Required SDK libraries are missing: " + ", ".join(missing))

    stamp = os.path.join(lib_dst, ".installed")
    with open(stamp, "w") as f:
        f.write("")

    print(f"Installed {count} libraries to {lib_dst}")

if __name__ == "__main__":
    main()
