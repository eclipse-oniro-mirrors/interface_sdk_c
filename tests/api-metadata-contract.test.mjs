import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import Ajv from 'ajv/dist/2020.js';
import YAML from 'yaml';

const root = dirname(dirname(fileURLToPath(import.meta.url)));
const schemaPath = join(root, 'docs/api-metadata/c-api-metadata.schema.json');
const examplePath = join(root, 'docs/api-metadata/c-api-metadata.example.yaml');
const metadataGuidePath = join(root, 'docs/AGENTS-api-metadata.md');
const commonContractPath = join(root, 'docs/AGENTS-api-common-contract.md');
const agentsIndexPath = join(root, 'AGENTS.md');

const schema = JSON.parse(readFileSync(schemaPath, 'utf8'));
const example = YAML.parse(readFileSync(examplePath, 'utf8'));
const metadataGuide = readFileSync(metadataGuidePath, 'utf8');
const commonContract = readFileSync(commonContractPath, 'utf8');
const agentsIndex = readFileSync(agentsIndexPath, 'utf8');

const validate = new Ajv({
  allErrors: true,
  allowUnionTypes: true,
  formats: { date: true },
}).compile(schema);

function clone(value) {
  return structuredClone(value);
}

function expectInvalid(name, value) {
  const instance = clone(example);
  instance.apis[0].counterpart = value;
  assert.equal(validate(instance), false, `${name} should be rejected`);
}

function hasDuplicateCounterpartTarget(targets) {
  const seen = new Set();
  return targets.some((target) => {
    const key = `${target.language}:${target.apiId}`;
    if (seen.has(key)) {
      return true;
    }
    seen.add(key);
    return false;
  });
}

test('schema and example stay synchronized', () => {
  assert.equal(schema.properties.schemaVersion.const, '2.0.0');
  assert.equal(schema.$id, 'https://openharmony.io/schemas/api-metadata/c-api-metadata-2.0.0.json');
  assert.equal(example.schemaVersion, '2.0.0');
  assert.equal(validate(example), true, JSON.stringify(validate.errors));
  assert.deepEqual(example.apis[0].counterpart, {
    status: 'bound',
    targets: [
      {
        language: 'arkts',
        apiId: 'sensor.getInfos',
        differences: ['error-reporting', 'type-mapping'],
      },
    ],
  });
});

test('counterpart accepts valid states and is required', () => {
  const bound = clone(example);
  assert.equal(validate(bound), true, JSON.stringify(validate.errors));

  const none = clone(example);
  none.apis[0].counterpart = { status: 'none', targets: [] };
  assert.equal(validate(none), true, JSON.stringify(validate.errors));

  const multipleDistinctTargets = clone(example);
  multipleDistinctTargets.apis[0].counterpart.targets.push({
    language: 'arkts',
    apiId: 'sensor.open',
    differences: ['naming'],
  });
  assert.equal(validate(multipleDistinctTargets), true, JSON.stringify(validate.errors));
  assert.equal(
    hasDuplicateCounterpartTarget(multipleDistinctTargets.apis[0].counterpart.targets),
    false,
    'distinct counterpart targets must pass the language+apiId uniqueness check',
  );

  // counterpart is required: a current document may not leave the relationship unresolved.
  const missing = clone(example);
  delete missing.apis[0].counterpart;
  assert.equal(validate(missing), false, 'missing counterpart must be rejected');
});

test('counterpart rejects duplicate targets', () => {
  assert.equal(
    schema.$defs.counterpartTarget.properties.language.const,
    'arkts',
    'C metadata counterpart targets must point to ArkTS APIs only',
  );

  const target = { language: 'arkts', apiId: 'sensor.getInfos', differences: ['error-reporting'] };
  expectInvalid('exactly duplicate target', {
    status: 'bound',
    targets: [clone(target), clone(target)],
  });

  const sameApiIdWithDifferentDifferences = clone(example);
  sameApiIdWithDifferentDifferences.apis[0].counterpart = {
    status: 'bound',
    targets: [
      { language: 'arkts', apiId: 'sensor.getInfos', differences: ['error-reporting'] },
      { language: 'arkts', apiId: 'sensor.getInfos', differences: ['type-mapping'] },
    ],
  };
  // JSON Schema uniqueItems cannot express language+apiId composite uniqueness.
  // Keep the provider representation schema-compatible with the shared contract and
  // assert the stronger uniqueness rule here before ODK/common closure validation.
  assert.equal(
    validate(sameApiIdWithDifferentDifferences),
    true,
    'The schema representation should remain aligned with the shared contract',
  );
  assert.equal(
    hasDuplicateCounterpartTarget(sameApiIdWithDifferentDifferences.apis[0].counterpart.targets),
    true,
    'same language+apiId with different differences must be detected as duplicate',
  );
});

test('counterpart rejects invalid states and target shapes', () => {
  expectInvalid('unknown status', { status: 'maybe' });
  expectInvalid('bound without targets', { status: 'bound' });
  expectInvalid('none with target', {
    status: 'none',
    targets: [{ language: 'arkts', apiId: 'sensor.getInfos', differences: ['naming'] }],
  });
  expectInvalid('same-language target', {
    status: 'bound',
    targets: [{ language: 'c', apiId: 'sensor.get_infos', differences: ['naming'] }],
  });
  expectInvalid('empty differences', {
    status: 'bound',
    targets: [{ language: 'arkts', apiId: 'sensor.getInfos', differences: [] }],
  });
  expectInvalid('unknown difference category', {
    status: 'bound',
    targets: [{ language: 'arkts', apiId: 'sensor.getInfos', differences: ['unknown-category'] }],
  });
  expectInvalid('unknown target property', {
    status: 'bound',
    targets: [
      {
        language: 'arkts',
        apiId: 'sensor.getInfos',
        differences: ['naming'],
        evidence: 'not part of the provider contract',
      },
    ],
  });
});

test('AGENTS and provider guide keep the knowledge contract synchronized', () => {
  assert.match(agentsIndex, /C API metadata format and schema/);
  assert.doesNotMatch(agentsIndex, /C API 知识metadata-format/);
  assert.match(agentsIndex, /ohos-design-api-common-contract/);
  assert.match(metadataGuide, /schemaVersion: 2\.0\.0/);
  assert.match(metadataGuide, /`counterpart`/);
  assert.match(metadataGuide, /API common skill/);
  assert.match(metadataGuide, /targets\[\]\.language[\s\S]*arkts/);
  assert.match(commonContract, /https:\/\/gitcode\.com\/openharmony-sig\/agents/);
  assert.match(commonContract, /--global[\s\S]*--yes/);
  assert.doesNotMatch(commonContract, /xiadengping20241118\/agents\.git/);
  assert.doesNotMatch(commonContract, /feat\/api-common-contract/);
  assert.doesNotMatch(commonContract, /merge_requests\/10/);
});
