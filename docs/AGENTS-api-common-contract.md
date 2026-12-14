# API common contract integration

This repository consumes the shared ArkTS/C API contract semantics from the external `ohos-design-api-common-contract` skill.

The skill owns:

- counterpart status and reciprocal binding rules;
- shared difference categories;
- shared API documentation principles;
- shared declaration-evidence principles;
- shared migration principles;
- the abstract language-provider protocol.

This repository owns only the C representation of those rules. It must not redefine the shared categories or counterpart semantics.

When generating or validating C API metadata that contains `counterpart`, load the shared skill first, then apply the C metadata schema, naming, ABI, and Doxygen rules from this repository.

If the skill is not installed, install it with:

```bash
npx @openharmonyinsight/skills@latest add \
  https://gitcode.com/openharmonyinsight/openharmony-skills \
  --skill ohos-design-api-common-contract \
  --agent codex \
  --global
```

Replace `codex` with the current agent name. Do not start cross-language API contract generation until this prerequisite is loaded.
