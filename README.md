# tree-sitter-jelly

[![CI](https://github.com/grammar-grove/tree-sitter-jelly/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-jelly/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for Jelly, the language of Jellycuts, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

The grammar starts from the source files of [OpenJelly/tree-sitter-jelly](https://github.com/OpenJelly/tree-sitter-jelly)
at commit `2ab3767f26c4b1233a31bf6ea9da58823331865d`. Upstream history was not carried over, and the tests here were
written anew. The repository is not a fork: do not merge upstream into it.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Known limitations

- Only `//` and `/* */` comments are read; a `#` line is a flag (`#Name: value`).
- `else if` and dictionary literals are errors.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream author's copyright retained.
