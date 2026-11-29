---
name: pbl2-raylib-ui
description: Design, implement, or review the Japanese-learning desktop UI in PBL2's C++/raylib app, including typography, kana charts, search, study flows, and admin screens.
---

# PBL2 raylib UI

Use the project’s [design system](../../../DESIGN.md) for palette, typography, and interaction states. When the optional [Impeccable skill](https://github.com/pbakaus/impeccable) is installed locally, apply its layout and review guidance through native raylib rendering and screenshots.

- Treat the app as a Japanese study notebook. Use cream paper, sakura pink, rose ink, and light rules. Let kana, kanji, readings, and learning actions lead. Use English for app copy and explanations, and retain Japanese content.
- Show learners the term, meaning, reading, and named level. Keep typed identifiers available for internal selection and administrative tools.
- Start with `apps/raylib/UITheme.*`, `UiLayout.h`, `UiText.*`, and `UiInput.h` before changing screens. Reuse the rectangles used by input for drawing. Give hover, pressed, selection, disabled controls, and keyboard focus distinct treatments. Keep the text stationary during motion.
- Check font raster size, sampling, pixel alignment, and framebuffer scale using original-size crops. Keep draw, measure, wrap, ellipsis, caret, and input hit testing on common metrics. Keep revealed passwords on the private font path.
- For Alphabet, use the NHK order and visual grouping. Match by script and exact glyph, map every record to its ID, preserve extra records in secondary groups, and return focus and scroll to the source cell after closing details.
- Review native frames at 1366×768 and 1920×1080. Compare the same data, dimensions, and DPI before and after. Exercise keyboard, scrolling, resizing, empty states, and both account roles on copied data. Run the raylib build, `raylib_state`, and Windows `raylib_render`. Keep app behavior, data format, offline operation, and access rules intact.
