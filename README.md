<div align="center">

# SBMLParser
### Epitech — System Synthesis | Year 1

![Language](https://img.shields.io/badge/language-C-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2024-lightgrey?style=for-the-badge)
![Grade](https://img.shields.io/badge/grade-26%2F29_tests-brightgreen?style=for-the-badge)

</div>

A parser for SBML (Systems Biology Markup Language), the XML-based format used to describe biological models. Given an SBML file, it can list all tags, look up entities by ID, trace relationships between compartments, species, and reactions, and output results as JSON.

## How it works

```
src/
  main.c                   entry point, -h flag
  parser/
    parser.c               top-level dispatch (tags mode vs. -i info mode)
    get_args.c             flag parsing: -i <id>, -e, -json
    info.c                 resolve entity type from ID, dispatch to print functions
    search.c               relationship queries (species in comp, reactions by species...)
    comp/                  compartment parsing and sorting
    species/               species parsing and sorting
    reactions/             reaction parsing, reactant/product refs, sorting
    ids.c                  ID lookup helpers
    get_lines_between.c    extract XML block between two tags
  tags/
    tags.c                 XML tag scanning, attribute extraction, dedup
    tags_word_array.c      tokenizer for tag content
    sort_tags.c            merge sort for tags and attributes
  json/
    json.c                 JSON output dispatch
    json_base.c            compartment and species JSON formatting
    json_refs.c            reaction reactants/products JSON formatting
  readfile.c               read file into line array
  final_print.c            relationship print functions
  utils.c                  shared string helpers
include/
  sbml.h                   all structs: sbml_t, comp_t, specie_t, react_t, tag_t, ...
```

Without flags, the parser scans every line for `<...>` blocks, extracts the tag name and attribute names, deduplicates by tag type, sorts everything alphabetically with merge sort, and prints the hierarchy.

With `-i <id>`, it identifies whether the ID refers to a compartment, species, or reaction, then prints structured information about that entity. Adding `-e` traces its relationships outward: species in a compartment, reactions involving a species, etc. Adding `-json` switches the output format.

## Build & Run

```bash
make
./SBMLparser model.sbml
./SBMLparser model.sbml -i comp1
./SBMLparser model.sbml -i r1 -e
./SBMLparser model.sbml -i s1 -e -json
./SBMLparser -h
```

## A few things worth noting

All three entity types (compartments, species, reactions) are stored as linked lists and sorted with merge sort before printing. This guarantees deterministic output order regardless of the order they appear in the file, which matters for the test suite.

Reactions have two sub-lists: reactants and products, both as `s_ref_t` linked lists with stoichiometry. The JSON output for reactions serializes both lists separately.

The tag scanner is intentionally separate from the semantic parser. The tag pass just finds XML node names and their attribute names without caring about SBML semantics. The semantic parsers (`parse_comp`, `parse_specie`, `parse_react`) are independent and use `get_lines_between` to scope their search to the right XML section.

---

Built as part of my Epitech curriculum (Promo 2028).
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
