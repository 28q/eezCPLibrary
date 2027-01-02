# Dashboard data format (v1)

The helper's `index.md` is the authority for paths, titles and order.
`catalog_index.py` writes two ordinary JSON assets in the same publish hook
that produces the evidence-based status map. The PR workflow runs the same
generator **after** applying its preview titles, operations and badge snapshot.
Neither file is a JavaScript bundle or a hand-edited copy of the catalog.

- `assets/catalog-index.json`: `{v,rev,labels,cards,operations,preview}`. A card is
  `[path,title,kind,status,category,tagsOrNull,examplesOrNull]`. An operation is
  `[id,family,title,path,aliases,anchorOrNull]`. `tags === null` means that the
  original card did not have guide metadata. Labels carry the public text,
  description and symbol for each status. The path is relative to the site root.
  The bounded `preview` repeats only display captions: `cards[path]` is
  `[displayStatement,cost]` and `operations[id]` is `[problem,result]` for up to
  the first 48 items per kind. These captions do not make it a rich search index.
- `assets/catalog-guides.json`: `{v,rev,cards,operations}`. `cards[path]` holds
  `[displayStatement,problem,summary,how,cost,given,find,constraints]` and
  `operations[id]` holds `[problem,result]`. The displayed statement is not
  necessarily the problem field. Preserve both for the existing scoring rules.
- `v` is the format number. `rev` is a content fingerprint over both payloads;
  only join files with equal `v` and `rev`. Even a change to prose alone must
  invalidate a previously served pair.
- The independent full-text source/code index remains at `assets/search-index.json`.
  It is not loaded as part of either catalog tier.

`check_catalog.py SITE GENERATED_SOURCE` checks all rows against the helper
inventory and metadata, including real rendered route existence. The existing
operation catalog test checks exact per-operation anchors, and the original
search ranking/coverage suites use the complete merged records, **not** the
small subset of cards initially present in the HTML.
