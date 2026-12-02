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

"""Assemble a standalone L1 ARMv7 sysroot without modifying build inputs."""

import argparse
import os
from pathlib import Path
import shutil
import tarfile
import tempfile


MULTILIB = Path("usr/lib/arm-linux-ohos/a7_softfp_neon-vfpv4")
MUSL_HEADERS = Path("usr/include/arm-linux-ohos")
HEADER_ALIASES = {}
JSI_LIBRARIES = ("libace_common.so", "libace_native_engine.so", "libjsi.so")


def require_file(path):
    if not path.is_file():
        raise FileNotFoundError(f"Required SDK input is missing: {path}")
    return path


def dep_path(path):
    return os.path.relpath(path).replace("$", "$$").replace(" ", "\\ ")


def package(out, archive, depfile):
    musl = out / "sysroot"
    capi = out / "sysroot_lite"
    headers = [require_file(musl / MUSL_HEADERS / name)
               for name in ("stdio.h", "stdlib.h", "pthread.h")]
    startup = [require_file(musl / MULTILIB / name)
               for name in ("Scrt1.o", "crti.o", "crtn.o", "libc.so", "libpthread.a")]
    public_headers = [
        require_file(capi / "include/global/oh_resource.h"),
        require_file(capi / "include/jsi/jsi.h"),
        require_file(capi / "include/jsi/jsi_module.h"),
        require_file(capi / "include/jsi/jsi_types.h"),
        require_file(capi / "include/jsi/memory_heap.h"),
    ]
    for name in HEADER_ALIASES.values():
        require_file(capi / "include" / name)
    # libc comes from the Musl multilib tree.
    # Only the OH C API libraries have their build outputs at the product root.
    require_file(capi / "lib/liboh_resource_capi.so")
    libraries = [require_file(out / "liboh_resource_capi.so")]
    libraries.extend(require_file(out / name) for name in JSI_LIBRARIES)

    archive.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=archive.parent) as temporary:
        stage = Path(temporary)
        sdk = stage / "sysroot_lite"
        include = sdk / "include"
        lib = sdk / "lib"
        shutil.copytree(musl / "usr", sdk / "usr", symlinks=True)
        lib.mkdir(parents=True)
        for src in public_headers:
            dst = include / src.relative_to(capi / "include")
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(src, dst)
        for name, target in HEADER_ALIASES.items():
            (include / name).symlink_to(target)
        for src in libraries:
            shutil.copy2(src, sdk / MULTILIB / src.name)
        for name in ("libc.so", *(src.name for src in libraries)):
            (lib / name).symlink_to(Path("..") / MULTILIB / name)
        with tarfile.open(stage / archive.name, "w:gz") as result:
            result.add(sdk, arcname=sdk.name)
        os.replace(stage / archive.name, archive)

    if depfile:
        depfile.parent.mkdir(parents=True, exist_ok=True)
        musl_inputs = sorted(path for path in (musl / "usr").rglob("*") if path.is_file())
        dependencies = sorted(set(public_headers + libraries + musl_inputs + headers + startup))
        depfile.write_text(f"{dep_path(archive)}: {' '.join(map(dep_path, dependencies))}\n",
                           encoding="utf-8")
    print(f"Packaged ARM Linux Lite SDK: {archive}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("product_out", type=Path)
    parser.add_argument("archive", type=Path)
    parser.add_argument("--depfile", type=Path)
    args = parser.parse_args()
    package(args.product_out, args.archive, args.depfile)


if __name__ == "__main__":
    main()
