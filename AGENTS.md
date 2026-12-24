# AGENTS.md

## Repository Overview

OpenHarmony C API declaration repository. The repository stores public `.h`
declaration files and the tooling used to build and validate the Native SDK.

## API Design Knowledge Index（知识分类）

AI agents and tools must use this root `AGENTS.md` as the stable knowledge entry.
They must not assume or hardcode repository-internal paths; if a document moves,
update only the links in this index.

| 知识分类 | Required when | Entry |
|----------------|---------------|-------|
| C API metadata format and schema | generating, validating, or consuming C metadata | [AGENTS-api-metadata.md](./docs/AGENTS-api-metadata.md) |
| C API naming and ABI rules | naming a new symbol or reviewing public C API design | [capi_naming.md](./docs/capi_naming.md) |
| C API declaration-comment and user-facing API rules | writing or validating Doxygen/API documentation | [user_guide.md](./docs/user_guide.md) |
| Adding C API build targets and NDK version metadata | adding a library/header target or determining introduction version | [howto_add.md](./docs/howto_add.md) |
| C API / NDK build pipeline internals | working on `build/ohos/ndk` scripts, header processing, syscap/ANI cleanup, or Native SDK artifact layout | [AGENTS-build-pipeline.md](./docs/AGENTS-build-pipeline.md) |
| API common contract integration | every API design or validation task | Prerequisite: `ohos-design-api-common-contract` skill → [AGENTS-api-common-contract.md](./docs/AGENTS-api-common-contract.md) |

The C metadata guide dynamically links to:

- Schema: `c-api-metadata.schema.json`
- Example: `c-api-metadata.example.yaml`

Consumers must resolve those artifacts through
[AGENTS-api-metadata.md](./docs/AGENTS-api-metadata.md), not by hardcoding their
paths.

For API contract generation, load the API common contract skill first for shared version,
availability, multi-device support and behavior differences, and cross-language
counterpart relationships; then load the mandatory C API 知识metadata-format
entry and the naming/comment/build entries that apply to the task.
A deterministic shared rule must be used directly and cited as the evidence source;
do not ask the developer to reconfirm a fact already resolved by that rule.

The C API / NDK build pipeline knowledge (target registration, subsystem BUILD
templates, header processing, syscap/ANI cleanup, archive packaging) is indexed
under [AGENTS-build-pipeline.md](./docs/AGENTS-build-pipeline.md); load the
relevant stage docs there when working on `build/ohos/ndk` scripts or Native SDK
artifact layout.

## Important Notes

- C API 是系统与应用之间的 C 语言契约，接口稳定性和 ABI 兼容性必须优先考虑。
- 新增或修改 API 时，应遵守本仓文档注释规范和 C API 编码规范。
- 元数据格式属于 interface_sdk_c 仓 C API 知识库，不改变现有头文件构建流程。
