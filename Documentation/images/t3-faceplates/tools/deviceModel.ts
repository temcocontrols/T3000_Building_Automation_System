/**
 * Device model resolution — the webview mirror of the firmware's device-type tables.
 *
 * Source of truth (`T3000_Building_Automation_System`):
 *   T3000/global_define.h:1307-1345    enum PRODUCT_*      (= settings byte 19, `mini_type`)
 *   T3000/global_define.h              *_IN_A / *_IN_D / *_OUT_D / *_OUT_A constants
 *   T3000/BacnetInput.cpp:141          Reload_Unit_Type()  — input ranges from *_IN_A
 *   T3000/BacnetOutput.cpp:419         Fresh_Output_List() — *_OUT_D / *_OUT_A split
 *   T3000/global_function.cpp:17401    GetInputType()      (analog/digital per port)
 *   T3000/global_function.cpp:17159    GetOutputType()
 *   T3000/ProductModel.h               #define PM_*          (`product_class_id`)
 *
 * Counts follow the `*_IN_A` / `*_OUT_D` / `*_OUT_A` constants — the device sheet
 * Reload_Unit_Type() and Fresh_Output_List() read. GetInputType() / GetOutputType()
 * disagree for mini_type 3 (8 vs 11 inputs), 13 (2 vs 12 inputs, 1 DO + 1 AO vs
 * 0 DO + 1 AO) and 29 (37 vs 32 inputs, 3 vs 4 DO); the constants win.
 *
 * Channel → point map (confirmed with the customer):
 *   UI1..UIn → input  index  0..n-1        (IN1..INn)
 *   DO1..DOn → output index  0..do-1       (OUT1..OUTn)
 *   AO1..AOn → output index  do..do+ao-1   (OUT13..OUT24 on the T3-BB)
 */

import type { DeviceInfo } from '../types/device';

/** Registry ids of faceplate drawings that exist as dedicated layouts. */
export type FaceplateLayoutId = 'T3-BB';

/** `BAC_INPUT_ITEM_COUNT` / `BAC_OUTPUT_ITEM_COUNT` (global_define.h:441-442). */
export const MAX_INPUT_ITEMS = 64;
export const MAX_OUTPUT_ITEMS = 64;

export interface DeviceModel {
  /** Model family label (e.g. T3-BB). */
  label: string;
  /** `PRODUCT_*` value from settings byte 19, when it was read. */
  miniType: number | null;
  productClassId: number | null;
  /** Number of input channels (UI1..UIn). */
  inCount: number;
  /** Number of digital (relay / triac) outputs (DO1..DOn). */
  doCount: number;
  /** Number of analog outputs (AO1..AOn). */
  aoCount: number;
  /** Optional dedicated layout id; every model currently draws the default T3-BB layout. */
  layoutId: FaceplateLayoutId | null;
  /** True when the type could not be identified and the default T3-BB counts are used. */
  isFallback: boolean;
}

export interface DeviceModelInput {
  miniType?: number | null;
  productClassId?: number | null;
  productName?: string | null;
  nameShowOnTree?: string | null;
  showLabelName?: string | null;
}

interface ModelCounts {
  label: string;
  inCount: number;
  doCount: number;
  aoCount: number;
  layoutId?: FaceplateLayoutId;
}

/**
 * `mini_type` (settings byte 19) → channel counts.
 * Keys are the `PRODUCT_*` enum values of `global_define.h:1307-1345`.
 */
const MINI_TYPE_MODELS: Record<number, ModelCounts> = {
  0: { label: 'CM5', inCount: 18, doCount: 10, aoCount: 0 }, // CM5_MINIPANEL_IN_A 10 + CM5_MINIPANEL_IN_D 8
  1: { label: 'T3-BB', inCount: 32, doCount: 12, aoCount: 12, layoutId: 'T3-BB' }, // BIG_MINIPANEL
  5: { label: 'T3-BB', inCount: 32, doCount: 12, aoCount: 12, layoutId: 'T3-BB' }, // MINIPANELARM
  2: { label: 'T3-LB', inCount: 16, doCount: 6, aoCount: 4 }, // SMALL_MINIPANEL
  6: { label: 'T3-LB', inCount: 16, doCount: 6, aoCount: 4 }, // MINIPANELARM_LB
  // TINY_MINIPANEL — TINY_MINIPANEL_IN_A 11 / OUT_D 6 / OUT_A 2 (global_define.h;
  // BacnetInput.cpp Reload_Unit_Type + BacnetOutput.cpp Fresh_Output_List).
  3: { label: 'T3-TB', inCount: 11, doCount: 6, aoCount: 2 },
  4: { label: 'T3-TB', inCount: 8, doCount: 8, aoCount: 6 }, // TINY_EX_MINIPANEL — TINYEX 8 / 8 / 6
  7: { label: 'T3-TB', inCount: 8, doCount: 8, aoCount: 6 }, // MINIPANELARM_TB — TINYEX 8 / 8 / 6
  9: { label: 'TSTAT10', inCount: 10, doCount: 5, aoCount: 2 },
  30: { label: 'Hub', inCount: 10, doCount: 5, aoCount: 2 },
  31: { label: 'TSTAT11', inCount: 10, doCount: 5, aoCount: 2 },
  10: { label: 'T3-BMS', inCount: 0, doCount: 0, aoCount: 0 }, // T3_BMS_IN/OUT constants are 0 (virtual points)
  11: { label: 'T3-OEM', inCount: 12, doCount: 5, aoCount: 4 },
  14: { label: 'T3-OEM-12I', inCount: 14, doCount: 5, aoCount: 4 },
  12: { label: 'T3-TB-11I', inCount: 11, doCount: 6, aoCount: 5 }, // TB_11I_IN_A 11 / OUT_D 6 / OUT_A 5
  // FAN_MODULE — FAN_MODULE_IN_A 12 / FAN_MOUDLE_OUT_D 0 / FAN_MOUDLE_OUT_A 1.
  13: { label: 'T3-FAN-MODULE', inCount: 12, doCount: 0, aoCount: 1 },
  19: { label: 'T3-RMC', inCount: 18, doCount: 7, aoCount: 0 },
  21: { label: 'T3-ESP-LW', inCount: 0, doCount: 0, aoCount: 6 },
  22: { label: 'T3-NG3', inCount: 24, doCount: 8, aoCount: 5 },
  26: { label: 'T3-3IIC', inCount: 10, doCount: 0, aoCount: 3 },
  // RMC1232 — RMC1232_IN_A 32 / RMC1232_OUT_D 4 / RMC1232_OUT_A 0.
  29: { label: 'T3-RMC-1232', inCount: 32, doCount: 4, aoCount: 0 },
  // MINIPANELARM_NB — a router: BACNET_ROUTER_IN_A / _IN_D = 0, no output case.
  8: { label: 'T3-Nano', inCount: 0, doCount: 0, aoCount: 0 },
  // T3_AIRLAB — BacnetInput.cpp Fresh_Input_List: PM_AIRLAB_ESP32 → 32 inputs; no outputs.
  15: { label: 'T3-AIRLAB', inCount: 32, doCount: 0, aoCount: 0 },
  43: { label: 'T322AI', inCount: 22, doCount: 0, aoCount: 0 },
  44: { label: 'T38AI8AO6DO', inCount: 8, doCount: 6, aoCount: 8 },
  46: { label: 'T3PT12', inCount: 12, doCount: 0, aoCount: 0 },
  53: { label: 'T332AI', inCount: 32, doCount: 0, aoCount: 0 },
  95: { label: 'T36CTA', inCount: 24, doCount: 2, aoCount: 0 },
};

/**
 * `Getminitypename` (BacnetSetting.cpp:143-215) — the name T3000 shows for a `mini_type`.
 * Kept apart from the model labels because the firmware appends `(Asix)` to the
 * early boards (mini_type 1..4) and leaves a few product ids unnamed.
 */
const MINI_TYPE_DISPLAY_NAMES: Record<number, string> = {
  0: 'CM5',
  1: 'T3-BB',
  5: 'T3-BB',
  2: 'T3-LB',
  6: 'T3-LB',
  3: 'T3-TB',
  4: 'T3-TB',
  7: 'T3-TB',
  8: 'T3-Nano',
  9: 'TSTAT10',
  31: 'TSTAT11',
  30: 'Hub',
  11: 'T3-OEM',
  12: 'T3-TB-11I',
  13: 'T3-FAN-MODULE',
  14: 'T3-OEM-12I',
  19: 'T3-RMC',
  21: 'T3-ESP-LW',
  22: 'T3-NG3',
  26: 'T3-3IIC',
  29: 'T3-RMC-1232',
  10: 'T3-BMS',
};

/** Friendly name for a raw `mini_type` byte (settings page, diagnostics). */
export function getMiniTypeDisplayName(miniType: number): string {
  if (!Number.isFinite(miniType) || miniType < 0) return '';
  const base = MINI_TYPE_DISPLAY_NAMES[miniType] ?? MINI_TYPE_MODELS[miniType]?.label ?? '';
  if (!base) return `Unknown (${miniType})`;
  return miniType > 0 && miniType < 5 ? `${base}(Asix)` : base;
}

/** `product_class_id` (`PM_*`, ProductModel.h) → counts, for devices without a `mini_type` sub-model. */
const PRODUCT_CLASS_MODELS: Record<number, ModelCounts> = {
  50: { label: 'CM5', inCount: 18, doCount: 10, aoCount: 0 }, // PM_CM5
  65: { label: 'T3-AIRLAB', inCount: 32, doCount: 0, aoCount: 0 }, // PM_AIRLAB_ESP32 — Fresh_Input_List 32, no outputs
  43: { label: 'T322AI', inCount: 22, doCount: 0, aoCount: 0 }, // PM_T322AI
  44: { label: 'T38AI8AO6DO', inCount: 8, doCount: 6, aoCount: 8 }, // PM_T38AI8AO6DO
  46: { label: 'T3PT12', inCount: 12, doCount: 0, aoCount: 0 }, // PM_T3PT12
  53: { label: 'T332AI', inCount: 32, doCount: 0, aoCount: 0 }, // PM_T332AI_ARM
  95: { label: 'T36CTA', inCount: 24, doCount: 2, aoCount: 0 }, // PM_T36CTA
};

/** Product name → counts, the last resort when neither the settings nor the class id resolved. */
const NAME_MODELS: Array<{ pattern: RegExp; model: ModelCounts }> = [
  { pattern: /T3[\s_-]*BB/i, model: MINI_TYPE_MODELS[1] },
  { pattern: /T3[\s_-]*LB/i, model: MINI_TYPE_MODELS[2] },
  { pattern: /T3[\s_-]*TB[\s_-]*11/i, model: MINI_TYPE_MODELS[12] },
  { pattern: /T3[\s_-]*TB[\s_-]*EX/i, model: MINI_TYPE_MODELS[4] },
  { pattern: /T3[\s_-]*TB/i, model: MINI_TYPE_MODELS[3] },
  { pattern: /T3[\s_-]*TSTAT\s*11/i, model: MINI_TYPE_MODELS[31] },
  { pattern: /T3[\s_-]*TSTAT\s*10/i, model: MINI_TYPE_MODELS[9] },
  { pattern: /T3[\s_-]*HUB/i, model: MINI_TYPE_MODELS[30] },
  { pattern: /T3[\s_-]*OEM[\s_-]*12/i, model: MINI_TYPE_MODELS[14] },
  { pattern: /T3[\s_-]*OEM/i, model: MINI_TYPE_MODELS[11] },
  { pattern: /T3[\s_-]*NG3/i, model: MINI_TYPE_MODELS[22] },
  { pattern: /RMC[\s_-]*1232/i, model: MINI_TYPE_MODELS[29] },
  { pattern: /T3[\s_-]*ESP[\s_-]*RMC/i, model: MINI_TYPE_MODELS[19] },
  { pattern: /T3[\s_-]*ESP[\s_-]*LW/i, model: MINI_TYPE_MODELS[21] },
  { pattern: /T3[\s_-]*3IIC/i, model: MINI_TYPE_MODELS[26] },
  { pattern: /T3[\s_-]*FAN/i, model: MINI_TYPE_MODELS[13] },
  { pattern: /T38AI8AO6DO/i, model: MINI_TYPE_MODELS[44] },
  { pattern: /T322AI/i, model: MINI_TYPE_MODELS[43] },
  { pattern: /T332AI/i, model: MINI_TYPE_MODELS[53] },
  { pattern: /T36CTA/i, model: MINI_TYPE_MODELS[95] },
  { pattern: /T3PT12/i, model: MINI_TYPE_MODELS[46] },
  { pattern: /CM5/i, model: MINI_TYPE_MODELS[0] },
];

function clampCount(value: number, max: number): number {
  if (!Number.isFinite(value) || value < 0) return 0;
  return Math.min(Math.floor(value), max);
}

export interface ProductClassInfo {
  /** C++ constant name (`PM_*`, ProductModel.h). */
  constant: string;
  /** Short note — e.g. a family whose exact model only comes from `mini_type`. */
  note?: string;
}

/** `product_class_id` → `PM_*` name, for diagnostics (what the device record actually says). */
const PRODUCT_CLASS_INFO: Record<number, ProductClassInfo> = {
  10: { constant: 'PM_TSTAT10' },
  35: { constant: 'PM_MINIPANEL', note: 'MiniPanel family — sub-model comes from mini_type' },
  43: { constant: 'PM_T322AI' },
  44: { constant: 'PM_T38AI8AO6DO' },
  46: { constant: 'PM_T3PT12' },
  50: { constant: 'PM_CM5' },
  53: { constant: 'PM_T332AI_ARM' },
  62: { constant: 'PM_TSTAT_AQ' },
  65: { constant: 'PM_AIRLAB_ESP32' },
  72: { constant: 'PM_T3_LC' },
  74: { constant: 'PM_MINIPANEL_ARM', note: 'MiniPanel ARM family — sub-model comes from mini_type' },
  87: { constant: 'PM_ESP32_T38AI8AO6DO' },
  88: {
    constant: 'PM_ESP32_T3_SERIES',
    note: 'ESP32 T3 series — several sub-models, the exact model comes from mini_type',
  },
  89: { constant: 'PM_ESP32_T322AI' },
  95: { constant: 'PM_T36CTA' },
  97: { constant: 'PM_FAN_MODULE' },
  120: { constant: 'PM_LightingController' },
  254: { constant: 'PM_THIRD_PARTY_DEVICE' },
};

export function getProductClassInfo(productClassId: number | null | undefined): ProductClassInfo | null {
  if (productClassId == null || !Number.isFinite(productClassId)) return null;
  return PRODUCT_CLASS_INFO[productClassId] ?? null;
}

function matchName(input: DeviceModelInput): { model: ModelCounts; pattern: RegExp } | undefined {
  const haystack = [input.productName, input.nameShowOnTree, input.showLabelName]
    .filter((part): part is string => typeof part === 'string' && part.trim().length > 0)
    .join(' ');
  if (!haystack) return undefined;
  const entry = NAME_MODELS.find((candidate) => candidate.pattern.test(haystack));
  return entry ? { model: entry.model, pattern: entry.pattern } : undefined;
}

function normaliseNumber(value: number | null | undefined, min = 0): number | null {
  return typeof value === 'number' && Number.isFinite(value) && value >= min ? value : null;
}

function buildModel(counts: ModelCounts, miniType: number | null, productClassId: number | null): DeviceModel {
  // Counts come from the device-type constants only (`*_IN_A` / `*_OUT_D` / `*_OUT_A`).
  // The settings block also carries max_in / max_out (bytes 267 / 268), but those are the
  // user-editable ESP32 table sizes, not the hardware channel count — e.g. a T3-Nano
  // (mini_type 8, MINIPANELARM_NB → BACNET_ROUTER_IN_A = 0) reported max_in 80 /
  // max_out 70; the drawing must stay on the constants' 0 UI / 0 DO / 0 AO.
  const inCount = clampCount(counts.inCount, MAX_INPUT_ITEMS);
  const doCount = clampCount(counts.doCount, MAX_OUTPUT_ITEMS);
  const aoCount = clampCount(counts.aoCount, Math.max(0, MAX_OUTPUT_ITEMS - doCount));

  return {
    label: counts.label,
    miniType,
    productClassId,
    inCount,
    doCount,
    aoCount,
    layoutId: counts.layoutId ?? null,
    isFallback: false,
  };
}

export interface DeviceModelMatch {
  model: DeviceModel;
  /** Which rule identified the model. */
  rule: 'mini_type' | 'product_class' | 'name';
  /** The product-name pattern that matched (rule === 'name'). */
  pattern?: string;
}

/**
 * Resolve the model and report which rule matched — `mini_type` first, then
 * `product_class_id`, then the free-text product name. Null when nothing matches.
 */
export function matchDeviceModel(input: DeviceModelInput): DeviceModelMatch | null {
  const miniType = normaliseNumber(input.miniType);
  const productClassId = normaliseNumber(input.productClassId);

  if (miniType != null && MINI_TYPE_MODELS[miniType]) {
    return {
      model: buildModel(MINI_TYPE_MODELS[miniType], miniType, productClassId),
      rule: 'mini_type',
    };
  }
  if (productClassId != null && PRODUCT_CLASS_MODELS[productClassId]) {
    return {
      model: buildModel(PRODUCT_CLASS_MODELS[productClassId], miniType, productClassId),
      rule: 'product_class',
    };
  }
  const named = matchName(input);
  if (named) {
    return {
      model: buildModel(named.model, miniType, productClassId),
      rule: 'name',
      pattern: named.pattern.source,
    };
  }
  return null;
}

/**
 * Resolve the hardware model (counts + drawing) from whatever is known about a device.
 * Returns null when nothing identifies the model — see `matchDeviceModel` for the rule and
 * `DEFAULT_FALLBACK_MODEL` for what the faceplate draws when unresolved.
 */
export function resolveDeviceModel(input: DeviceModelInput): DeviceModel | null {
  return matchDeviceModel(input)?.model ?? null;
}

/**
 * Draws when the device type cannot be resolved: the default T3-BB sheet counts.
 * `isFallback` marks the model so the UI can say the counts are a default, not the truth.
 */
export const DEFAULT_FALLBACK_MODEL: DeviceModel = {
  label: 'Unresolved',
  miniType: null,
  productClassId: null,
  inCount: 32,
  doCount: 12,
  aoCount: 12,
  layoutId: 'T3-BB',
  isFallback: true,
};

/** Convenience wrapper for the device record only (no settings read). */
export function resolveDeviceModelFromRecord(device: DeviceInfo | null | undefined): DeviceModel | null {
  if (!device) return null;
  return resolveDeviceModel({
    productClassId: device.productClassId,
    productName: device.productName,
    nameShowOnTree: device.nameShowOnTree,
    showLabelName: device.showLabelName,
  });
}

export type ChannelKind = 'UI' | 'DO' | 'AO';

export interface ChannelRef {
  /** Channel id drawn on the faceplate: UI1.., DO1.., A13.. (analog outputs continue the output numbering). */
  id: string;
  kind: ChannelKind;
  /** Point table the channel reads (and, for DO, writes). */
  pointType: 'input' | 'output';
  /** 1-based point number as T3000 names it (IN1 / OUT13). */
  pointNumber: number;
  /** 0-based row index in the point table (`inputIndex` / `outputIndex`). */
  index: number;
}

/**
 * Channel id: `UI1..UIn` for inputs, `DO1..DOn` for relay outputs, and
 * `A(doCount+1)..A(doCount+aoCount)` for analog outputs (OUT13 = A13, OUT24 = A24).
 */
export function channelIdFor(kind: ChannelKind, position: number): string {
  return kind === 'AO' ? `A${position}` : `${kind}${position}`;
}

/**
 * Channel map for a model:
 *   UI1..UIn → input  0..n-1
 *   DO1..DOn → output 0..do-1
 *   A(do+1)..A(do+ao) → output do..do+ao-1
 */
export function buildChannelMap(model: DeviceModel): ChannelRef[] {
  const channels: ChannelRef[] = [];
  for (let i = 0; i < model.inCount; i++) {
    channels.push({ id: channelIdFor('UI', i + 1), kind: 'UI', pointType: 'input', pointNumber: i + 1, index: i });
  }
  for (let i = 0; i < model.doCount; i++) {
    channels.push({ id: channelIdFor('DO', i + 1), kind: 'DO', pointType: 'output', pointNumber: i + 1, index: i });
  }
  for (let i = 0; i < model.aoCount; i++) {
    const index = model.doCount + i;
    channels.push({
      id: channelIdFor('AO', index + 1),
      kind: 'AO',
      pointType: 'output',
      pointNumber: index + 1,
      index,
    });
  }
  return channels;
}

/** Human-readable channel → point map, e.g. "UI1..UI10 → IN1..IN10 · DO1..DO5 → OUT1..OUT5 · A6..A7 → OUT6..OUT7". */
export function describeChannelMap(model: DeviceModel): string {
  const parts: string[] = [];
  if (model.inCount > 0) {
    parts.push(
      model.inCount === 1 ? 'UI1 → IN1' : `UI1..UI${model.inCount} → IN1..IN${model.inCount}`
    );
  }
  if (model.doCount > 0) {
    parts.push(
      model.doCount === 1 ? 'DO1 → OUT1' : `DO1..DO${model.doCount} → OUT1..OUT${model.doCount}`
    );
  }
  if (model.aoCount > 0) {
    const first = model.doCount + 1;
    const last = model.doCount + model.aoCount;
    parts.push(
      model.aoCount === 1
        ? `A${first} → OUT${first}`
        : `A${first}..A${last} → OUT${first}..OUT${last}`
    );
  }
  return parts.join(' · ');
}
