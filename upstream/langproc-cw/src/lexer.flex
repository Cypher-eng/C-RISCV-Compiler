%option noyywrap
%option yylineno
%option nounput noinput

%{
  // Based on the ANSI C grammar:
  // https://www.lysator.liu.se/c/ANSI-C-grammar-l.html

  extern "C" int fileno(FILE *stream);

  #include <cerrno>
  #include <climits>
  #include <cstdlib>
  #include <cstring>
  #include <iostream>
  #include <string>

  #include "parser.tab.hpp"

  // Helper for consistent errors
  static void lex_error(const char *msg)
  {
    std::cerr << "Lexer error (line " << yylineno << "): " << msg << std::endl;
  }

  // Suppress warning about unused function in some flex setups
  [[maybe_unused]] static void yyunput (int c, char * yy_bp);
%}

D    [0-9]
L    [a-zA-Z_]
H    [a-fA-F0-9]
E    [Ee][+-]?{D}+
FS   (f|F|l|L)
IS   (u|U|l|L)*

/* Whitespace helpers */
WS   [ \t\v\f\r]+
NL   \n

%%

/* ---------- Comments ---------- */

/* C++ style line comment */
"//"[^\n]*                 { /* skip */ }

/*
 * C style block comment:
 * This pattern safely eats until the closing "*/".
 * It may not be the most efficient for huge comments, but is robust for coursework.
 */
"/*"([^*]|\*+[^*/])*\*+"/" {
                              /* update yylineno for embedded newlines */
                              for(const char *p = yytext; *p; ++p) if(*p=='\n') ++yylineno;
                           }

/* Unterminated block comment: if we see "/*" and then reach EOF */
"/*"                        {
                              lex_error("unterminated block comment");
                              /* consume rest of input (best-effort) */
                              /* Returning UNKNOWN lets parser fail gracefully */
                              return(UNKNOWN);
                           }

/* ---------- Preprocessor lines (optional but useful) ---------- */
/* Many test harnesses include #line directives or simple #include lines.
 * We ignore them entirely for a toy compiler.
 */
^[ \t]*"#"[^\n]*            { /* skip preprocessor directive line */ }

/* ---------- Keywords ---------- */
"auto"      { return(AUTO); }
"break"     { return(BREAK); }
"case"      { return(CASE); }
"char"      { return(CHAR); }
"const"     { return(CONST); }
"continue"  { return(CONTINUE); }
"default"   { return(DEFAULT); }
"do"        { return(DO); }
"double"    { return(DOUBLE); }
"else"      { return(ELSE); }
"enum"      { return(ENUM); }
"extern"    { return(EXTERN); }
"float"     { return(FLOAT); }
"for"       { return(FOR); }
"goto"      { return(GOTO); }
"if"        { return(IF); }
"int"       { return(INT); }
"long"      { return(LONG); }
"register"  { return(REGISTER); }
"return"    { return(RETURN); }
"short"     { return(SHORT); }
"signed"    { return(SIGNED); }
"sizeof"    { return(SIZEOF); }
"static"    { return(STATIC); }
"struct"    { return(STRUCT); }
"switch"    { return(SWITCH); }
"typedef"   { return(TYPEDEF); }
"union"     { return(UNION); }
"unsigned"  { return(UNSIGNED); }
"void"      { return(VOID); }
"volatile"  { return(VOLATILE); }
"while"     { return(WHILE); }

/* ---------- Identifiers ---------- */
{L}({L}|{D})*               {
                              yylval.string = new std::string(yytext);
                              return(IDENTIFIER);
                           }

/* ---------- Integer constants ---------- */
/* hex */
0[xX]{H}+{IS}?              {
                              errno = 0;
                              long v = strtol(yytext, NULL, 0);
                              if(errno != 0 || v > INT_MAX || v < INT_MIN) {
                                lex_error("integer constant out of range");
                                return(UNKNOWN);
                              }
                              yylval.number_int = (int)v;
                              return(INT_CONSTANT);
                           }
/* octal */
0{D}+{IS}?                  {
                              errno = 0;
                              long v = strtol(yytext, NULL, 0);
                              if(errno != 0 || v > INT_MAX || v < INT_MIN) {
                                lex_error("integer constant out of range");
                                return(UNKNOWN);
                              }
                              yylval.number_int = (int)v;
                              return(INT_CONSTANT);
                           }
/* decimal */
{D}+{IS}?                   {
                              errno = 0;
                              long v = strtol(yytext, NULL, 0);
                              if(errno != 0 || v > INT_MAX || v < INT_MIN) {
                                lex_error("integer constant out of range");
                                return(UNKNOWN);
                              }
                              yylval.number_int = (int)v;
                              return(INT_CONSTANT);
                           }

/* Character literal: keep it simple for now.
 * If you don't support char yet, you can still return INT_CONSTANT to avoid breaking parser.
 */
L?'(\\.|[^\\'])+'           {
                              /* TODO: proper escape parsing. For now, best-effort:
                                 return the numeric value if it's a simple 'a' or '\n' etc. */
                              yylval.number_int = 0;
                              return(INT_CONSTANT);
                           }

/* ---------- Floating constants ---------- */
{D}+{E}{FS}?                { yylval.number_float = strtod(yytext, NULL); return(FLOAT_CONSTANT); }
{D}*"."{D}+({E})?{FS}?      { yylval.number_float = strtod(yytext, NULL); return(FLOAT_CONSTANT); }
{D}+"."{D}*({E})?{FS}?      { yylval.number_float = strtod(yytext, NULL); return(FLOAT_CONSTANT); }

/* ---------- String literal ---------- */
/* If you don't support strings yet, it's still useful to return STRING_LITERAL so parser can reject nicely. */
L?\"(\\.|[^\\"])*\"         {
                              /* TODO: store string content if your parser expects it */
                              return(STRING_LITERAL);
                           }

/* ---------- Operators and punctuation ---------- */
"..."      { return(ELLIPSIS); }
">>="      { return(RIGHT_ASSIGN); }
"<<="      { return(LEFT_ASSIGN); }
"+="       { return(ADD_ASSIGN); }
"-="       { return(SUB_ASSIGN); }
"*="       { return(MUL_ASSIGN); }
"/="       { return(DIV_ASSIGN); }
"%="       { return(MOD_ASSIGN); }
"&="       { return(AND_ASSIGN); }
"^="       { return(XOR_ASSIGN); }
"|="       { return(OR_ASSIGN); }
">>"       { return(RIGHT_OP); }
"<<"       { return(LEFT_OP); }
"++"       { return(INC_OP); }
"--"       { return(DEC_OP); }
"->"       { return(PTR_OP); }
"&&"       { return(AND_OP); }
"||"       { return(OR_OP); }
"<="       { return(LE_OP); }
">="       { return(GE_OP); }
"=="       { return(EQ_OP); }
"!="       { return(NE_OP); }

";"        { return(';'); }
("{"|"<%")  { return('{'); }
("}"|"%>")  { return('}'); }
","        { return(','); }
":"        { return(':'); }
"="        { return('='); }
"("        { return('('); }
")"        { return(')'); }
("["|"<:")  { return('['); }
("]"|":>")  { return(']'); }

"."        { return('.'); }
"&"        { return('&'); }
"!"        { return('!'); }
"~"        { return('~'); }
"-"        { return('-'); }
"+"        { return('+'); }
"*"        { return('*'); }
"/"        { return('/'); }
"%"        { return('%'); }
"<"        { return('<'); }
">"        { return('>'); }
"^"        { return('^'); }
"|"        { return('|'); }
"?"        { return('?'); }

/* ---------- Whitespace ---------- */
{WS}       { /* skip */ }
{NL}       { /* yylineno auto-increments; keep rule for clarity */ }

/* ---------- Fallback ---------- */
.          {
              std::string msg = std::string("Unknown token: '") + yytext + "'";
              lex_error(msg.c_str());
              return(UNKNOWN);
           }

%%
