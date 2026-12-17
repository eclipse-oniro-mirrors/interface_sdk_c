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

from pathlib import Path
import shutil
import sys


def main():
    sdk_root = Path(sys.argv[1])
    include = Path(sys.argv[2], "sysroot_lite", "include")
    groups = {
        "global/resource_management_lite": "global",
        "arkui/jsi_lite": "jsi",
    }
    if sys.argv[3:] == ["hilog"]:
        groups["PerformanceAnalysisKit/hilog_lite"] = "hilog"
    for source, destination in groups.items():
        target = include / destination
        target.mkdir(parents=True, exist_ok=True)
        for header in sorted((sdk_root / source).glob("*.h")):
            shutil.copy2(header, target / header.name)
    (include / ".installed").touch()


if __name__ == "__main__":
    main()
