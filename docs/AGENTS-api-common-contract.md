# API common contract integration

This repository consumes the shared API common knowledge layer from the external `ohos-design-api-common-contract` skill.

The skill owns:

- cross-language counterpart relationship status and reciprocal binding rules represented by the `counterpart` field;
- shared API version and availability rules;
- shared multi-device support and behavior-difference rules;
- shared difference categories;
- shared API documentation principles;
- shared declaration-evidence principles;
- shared migration principles;
- the abstract language-provider protocol.

This repository owns only the C API provider representation of those rules. It must not redefine the shared version, multi-device, difference-category, or cross-language counterpart semantics.

When generating or validating C API metadata, load the shared skill first, then apply the C metadata schema, naming, ABI, and Doxygen rules from this repository.

If the skill is not installed, install it from the upstream repository:

```bash
npx @openharmonyinsight/skills@latest add \
  https://gitcode.com/openharmony-sig/agents \
  --skill ohos-design-api-common-contract \
  --agent codex \
  --global \
  --yes
```

Replace `codex` with the current agent name. Do not start API contract
generation until this prerequisite is loaded.
