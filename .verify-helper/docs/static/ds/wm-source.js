---
layout: null
---
"use strict";
{%- for entry in site.pages -%}
  {%- if entry.data.path == "fast/data-structure/DynamicWaveletMatrix.hpp" -%}
    globalThis.EEZ_WM_SOURCE = {{ entry.data.code | jsonify }};
    {%- break -%}
  {%- endif -%}
{%- endfor -%}
if (typeof module !== "undefined") module.exports = globalThis.EEZ_WM_SOURCE;
