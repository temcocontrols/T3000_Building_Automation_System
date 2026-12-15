# T3BB Panel Artwork — T3000 SVG Asset

## Summary

This change adds a versioned T3000 artwork package for the T3BB rack controller panel
shown in the reference screenshot. The package includes the source screenshot, proof
crops, a posterized flat-color reference, a renderer-safe SVG, and the scripts used to
regenerate the assets.

The first SVG trace exposed a renderer-compatibility issue: some viewers treated the
contour-only paths as blank. The shipped SVG now embeds the flat-color reference image
with both `href` and the older `xlink:href` attribute. This keeps the asset visible in
PhotoCraft and other SVG renderers while leaving a clean path for a future fully
hand-traced vector version.

## Artwork location

All artwork is stored under:

`Documentation/images/t3bb-panel-artwork/`

| File | Purpose |
|---|---|
| `T3BB-source.png` | Original source screenshot copied from `C:\temp\T3BB.png`. |
| `T3BB-full-panel.png` | Full-panel proof image used in this writeup. |
| `T3BB-io-header.png` | Top input/output header crop. |
| `T3BB-lower-panel.png` | Lower communications, status, and WiFi-option crop. |
| `T3BB-flat-reference.png` | Posterized flat-color reference used inside the SVG. |
| `T3BB-render-proof.png` | Local SVG render proof from `rsvg-convert`. |
| `T3BB-high-fidelity.svg` | Deliverable SVG asset with embedded reference and dual image references. |
| `trace_t3bb.py` | Build script that regenerates the flat reference and SVG. |
| `capture_t3bb_shots.py` | Script that generates the writeup crops. |

## Source panel overview

The reference panel is a vertical dark T3000 rack controller with two channel groups,
status indicators, terminal-style wiring zones, and a lower WiFi-option section.

![Full T3BB panel proof](images/t3bb-panel-artwork/T3BB-full-panel.png)

## Input/output header

The upper section shows the input and output channel columns with row labels, numeric
values, green status blocks, and small indicator LEDs.

![Input and output header crop](images/t3bb-panel-artwork/T3BB-io-header.png)

## Lower panel and wiring area

The lower section contains communications markers, terminal-style rows, colored status
dots, and the WiFi-option block.

![Lower panel crop](images/t3bb-panel-artwork/T3BB-lower-panel.png)

## SVG render proof

The SVG was rendered locally before commit to confirm that it is not blank.

![SVG render proof](images/t3bb-panel-artwork/T3BB-render-proof.png)

## Asset format notes

- Canvas: 257 × 500 source pixels.
- Background: white, matching the source screenshot.
- Embedded image: posterized PNG stored as base64 inside the SVG.
- Compatibility: both `href` and `xlink:href` are present for older renderers.
- Colors are grouped into dark body, slate, neutral, green status, blue accent, and
  red accent buckets.

## Known limitations

- This is not yet a fully editable hand-traced vector panel. Labels are preserved as
  raster detail inside the embedded reference.
- Channel labels and numeric values are not separate text elements in this revision.
- A future cleanup pass can rebuild rows, labels, icons, and status LEDs as native SVG
  rectangles, text nodes, and circular indicators.

## Validation performed

1. Loaded the source screenshot and confirmed dimensions: 257 × 500.
2. Generated a flat-color reference from the source palette.
3. Built the SVG with dual image attributes.
4. Rendered the SVG with `rsvg-convert` and inspected the resulting proof image.
5. Confirmed the panel body, upper I/O rows, lower wiring zone, and footer remain visible.

## Suggested PR title

`docs: add T3000 T3BB panel SVG artwork and render proof`

## Suggested PR description

### Added

- Versioned T3000 T3BB panel artwork under `Documentation/images/t3bb-panel-artwork/`.
- SVG deliverable with embedded flat-color reference and legacy `xlink:href` support.
- Source screenshot, full-panel proof, I/O header crop, and lower-panel crop.
- Regeneration scripts for the SVG and writeup screenshots.

### Fixed

- Replaced the blank contour-only SVG with a renderer-safe embedded-reference SVG.

### Validation

- Local SVG render produced a non-blank panel proof.
- Full-panel, header, lower-panel, and SVG-render evidence are stored with the feature.

### Follow-up

- Rebuild labels and indicators as native editable SVG elements if the panel will be
  reused in production T3000 UI design.
