#include "tree_sitter/parser.h"

enum TokenType {
  STRING_CHARS,
  MULTI_LINE_CHARS,
};

void *tree_sitter_jelly_external_scanner_create(void) { return NULL; }

void tree_sitter_jelly_external_scanner_destroy(void *payload) {}

unsigned tree_sitter_jelly_external_scanner_serialize(void *payload, char *buffer) { return 0; }

void tree_sitter_jelly_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

/* The text of a string up to its closing quotes or the next `${`. */
bool tree_sitter_jelly_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
  bool multi_line = valid_symbols[MULTI_LINE_CHARS];
  /* Both are valid only during error recovery. */
  if (multi_line == valid_symbols[STRING_CHARS]) {
    return false;
  }
  lexer->result_symbol = multi_line ? MULTI_LINE_CHARS : STRING_CHARS;

  bool has_content = false;
  while (!lexer->eof(lexer)) {
    lexer->mark_end(lexer);
    if (lexer->lookahead == '"') {
      if (!multi_line) {
        return has_content;
      }
      /* Three quotes close the string; one or two belong to the text. */
      unsigned quotes = 0;
      while (quotes < 3 && lexer->lookahead == '"') {
        lexer->advance(lexer, false);
        quotes++;
      }
      if (quotes == 3) {
        return has_content;
      }
    } else if (lexer->lookahead == '$') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '{') {
        return has_content;
      }
    } else if (lexer->lookahead == '\\') {
      lexer->advance(lexer, false);
      if (!lexer->eof(lexer)) {
        lexer->advance(lexer, false);
      }
    } else {
      lexer->advance(lexer, false);
    }
    has_content = true;
  }
  lexer->mark_end(lexer);
  return has_content;
}
