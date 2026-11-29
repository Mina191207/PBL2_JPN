---
name: PBL2 Japanese Learning
description: Pink sakura stationery for a Japanese study notebook on Windows.
colors:
  primary: "#ab355d"
  primary-hover: "#962748"
  primary-pressed: "#7e2443"
  rose-ink: "#a02f55"
  rose-paper: "#fce4ec"
  sakura: "#f284a7"
  selected: "#fce3ec"
  pressed: "#f7d4e1"
  focus: "#a52e54"
  background: "#faf5eb"
  parchment: "#fff0f5"
  card: "#fffdf9"
  border: "#aa768c"
  rule: "#ebcad8"
  text: "#4a323d"
  strong-text: "#35212b"
  muted: "#71515f"
  disabled: "#f2eae6"
  plum: "#472b3c"
  plum-raised: "#633447"
  plum-hover: "#78435a"
  plum-rule: "#906478"
  light-ink: "#fff8f2"
  error: "#962f4d"
  error-surface: "#fbe5e7"
  success: "#3f664c"
  success-surface: "#e9f1e5"
typography:
  display:
    fontFamily: "Noto Sans JP"
    fontSize: "61px"
    fontWeight: 500
  headline:
    fontFamily: "Noto Sans JP"
    fontSize: "43px"
    fontWeight: 500
  title:
    fontFamily: "Noto Sans JP"
    fontSize: "24px"
    fontWeight: 500
  body:
    fontFamily: "Noto Sans JP"
    fontSize: "18px"
    fontWeight: 500
  control:
    fontFamily: "Noto Sans JP"
    fontSize: "17px"
    fontWeight: 500
  label:
    fontFamily: "Noto Sans JP"
    fontSize: "15px"
    fontWeight: 500
rounded:
  control: "9px"
  nav-item: "10px"
  panel: "14px"
  ticket: "15px"
  dialog: "16px"
spacing:
  control-inset: "8px"
  field-inset: "10px"
  quiz-inset: "12px"
  panel-inset: "16px"
  dashboard-gap: "22px"
components:
  button-primary:
    backgroundColor: "{colors.primary}"
    textColor: "{colors.card}"
    typography: "{typography.control}"
    rounded: "{rounded.control}"
  button-primary-hover:
    backgroundColor: "{colors.primary-hover}"
  button-primary-pressed:
    backgroundColor: "{colors.primary-pressed}"
  button-secondary:
    backgroundColor: "{colors.card}"
    textColor: "{colors.text}"
    typography: "{typography.control}"
    rounded: "{rounded.control}"
  button-dark:
    backgroundColor: "{colors.plum-raised}"
    textColor: "{colors.light-ink}"
    typography: "{typography.label}"
    rounded: "{rounded.control}"
  field:
    backgroundColor: "{colors.card}"
    textColor: "{colors.text}"
    typography: "{typography.body}"
    rounded: "{rounded.control}"
  navigation-active:
    backgroundColor: "{colors.rose-paper}"
    textColor: "{colors.rose-ink}"
    typography: "{typography.control}"
    rounded: "{rounded.nav-item}"
  panel:
    backgroundColor: "{colors.card}"
    rounded: "{rounded.panel}"
  dialog:
    backgroundColor: "{colors.card}"
    rounded: "{rounded.dialog}"
  review-ticket:
    backgroundColor: "{colors.rose-paper}"
    textColor: "{colors.plum}"
    rounded: "{rounded.ticket}"
  review-ticket-answer:
    backgroundColor: "{colors.rose-ink}"
    textColor: "{colors.light-ink}"
    rounded: "{rounded.ticket}"
  quiz-choice:
    backgroundColor: "{colors.card}"
    textColor: "{colors.text}"
    typography: "{typography.control}"
  quiz-choice-selected:
    backgroundColor: "{colors.selected}"
---

# Design System: PBL2 Japanese Learning

## Overview

**Creative North Star: "Sakura study notebook"**

Warm paper, rose ink and a pink railway illustration give the Windows study app the feel of a stationery notebook. Light sheets keep the reading surface calm. Postcards, station markers and the review ticket carry the railway motif.

The raylib theme and screen drawing code define the runtime appearance. The tokens above describe that implementation in canvas pixels.

**Key Characteristics**

- Cream paper, blush accents and dark plum text.
- Dotted washi, angled tape and ticket perforations.
- Brief native motion at illustration entry and answer reveal.

## Colors

### Primary

- Use deep rose for primary actions and rose ink for selected navigation, study headers and the revealed ticket. Sakura pink marks the station track, perforations and quiz progress.
- Use rose paper for highlighted sheets and separate hover, pressed, selected and keyboard-focus states through fill, outline or both.

### Neutral

- Warm cream grounds the workspace. Near-white card paper holds forms and reading. Blush parchment supports washi and soft hover fills.
- Dark plum ink carries headings and body text. Use muted ink for labels and supporting copy. Use light ink on dark berry and plum surfaces.
- Use the stronger mauve border for fields, secondary buttons and quiz choices. Use the pale rule for panel edges and dividers. Pair error and success fills with explicit status text.

**The Outline Rule.** Give interactive controls a stronger boundary than paper dividers and show keyboard focus with a two-pixel rose outline.

## Typography

Use the bundled Noto Sans JP Medium face across Latin, Vietnamese and Japanese text. Sign-in uses 61 px display text, reduced to 45 px below 640 px of window height. Main page headers use 43 px and panel titles commonly use 24 px. Field values use 18 px, buttons 17 px and field labels 15 px. Wrapped text adds the larger of 4 px or one third of the font size, rounded down, to each line advance.

## Layout

The desktop window has an 800 × 560 px minimum. The left rail ranges from 220 to 264 px. The dashboard uses side-by-side panels with a 22 px gutter at usable content sizes of at least 820 × 490 px. Below either threshold, an 84 px action strip precedes the calendar or catalog summary. Sign-in keeps the form and framed artwork side by side and reduces the postcard caption below 500 px of artwork width. Long study text wraps within its reading panel and scrolls inside a clipped viewport when space runs out.

## Elevation & Depth

Most paper surfaces use tonal layering and fine outlines. Modal dialogs use four translucent plum layers with a 7 px downward offset over the scrim. Tape overlaps the image edge to suggest an attached postcard.

## Shapes

Shared controls use 9 px corners and paper panels use 14 px corners by default. The review ticket adds a dotted seam and circular edge notches. Washi uses 1.1 px dots on a 22 px grid. The tape is 23 px tall, rotated seven degrees counterclockwise, with a pale stripe.

## Components

### Buttons and fields

Primary buttons use solid rose and paper-colored text. Secondary buttons use paper fill, a one-pixel mauve outline and tinted interaction states. Fields use the same outline at rest, a 10 px horizontal inset and a larger text value below the label.

### Station navigation and postcard

The blush sidebar uses line icons and station dots on a sakura track. The current row has a rose-paper fill and a filled marker. The sign-in postcard opens with a diagonal paper-edge sweep and drifting petals over 760 ms.

### Review ticket and quiz

The blush review ticket compresses horizontally over the first half of its 420 ms turn. The dark rose face opens over the second half, with answer details in scrollable tiles below. The quiz places question progress in a rose header, choices in an outlined reading panel and Previous and Next beneath the answer viewport. A checked choice uses pink fill and a two-pixel rose outline. Windows client animation settings control motion, with `PBL2_REDUCE_MOTION=1` forcing the reduced-motion state. Reduced motion shows the final artwork and revealed card immediately.
