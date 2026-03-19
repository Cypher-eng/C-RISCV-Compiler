%code requires {
    #include "ast.hpp"
    #include "ast_float_constant.hpp"
    #include "enum_table.hpp"
    #include "typedef_table.hpp"
    using namespace ast;

    extern int yylineno;
    extern char* yytext;
    extern Node* g_root;
    extern FILE* yyin;

    int yylex(void);
    void yyerror(const char*);
    int yylex_destroy(void);
}

%code {
    static int g_enum_next_value = 0;
}

%define parse.error detailed
%define parse.lac full

%union {
  Node* node;
  NodeList* node_list;
  int number_int;
  double number_float;
  std::string* string;
  TypeSpecifier type_specifier;
  yytokentype token;
}

%token <string> IDENTIFIER TYPE_NAME
%token <number_int> INT_CONSTANT
%token <number_float> FLOAT_CONSTANT
%token <string> STRING_LITERAL

%token PTR_OP INC_OP DEC_OP LEFT_OP RIGHT_OP LE_OP GE_OP EQ_OP NE_OP AND_OP OR_OP
%token MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN ADD_ASSIGN SUB_ASSIGN LEFT_ASSIGN RIGHT_ASSIGN AND_ASSIGN XOR_ASSIGN OR_ASSIGN
%token TYPEDEF EXTERN STATIC AUTO REGISTER SIZEOF
%token CHAR SHORT INT LONG SIGNED UNSIGNED FLOAT DOUBLE CONST VOLATILE VOID
%token STRUCT UNION ENUM ELLIPSIS
%token CASE DEFAULT IF ELSE SWITCH WHILE DO FOR GOTO CONTINUE BREAK RETURN
%token UNKNOWN

%type <node_list> translation_unit block_item_list
%type <node> external_declaration function_definition function_declaration global_declaration typedef_declaration enum_declaration
%type <node> statement compound_statement jump_statement declaration block_item
%type <node> switch_statement labeled_statement
%type <node> expression assignment_expression conditional_expression logical_or_expression logical_and_expression
%type <node> inclusive_or_expression exclusive_or_expression and_expression equality_expression relational_expression
%type <node> shift_expression additive_expression multiplicative_expression cast_expression unary_expression
%type <node> postfix_expression primary_expression array_access sizeof_expression
%type <node> pointer_dereference
%type <node> expression_opt for_init_opt
%type <node> parameter_list parameter_list_opt argument_expression_list argument_expression_list_opt
%type <node> enumerator enumerator_list

%type <type_specifier> type_specifier declaration_specifiers

%left OR_OP
%left AND_OP
%left '|'
%left '^'
%left '&'
%left EQ_OP NE_OP
%left '<' '>' LE_OP GE_OP
%left LEFT_OP RIGHT_OP
%left '+' '-'
%left '*' '/' '%'
%right UMINUS
%right '=' ADD_ASSIGN SUB_ASSIGN

%start ROOT
%%

ROOT
    : translation_unit { g_root = $1; }
    ;

translation_unit
    : external_declaration {
        $$ = new NodeList(NodePtr($1));
    }
    | translation_unit external_declaration {
        $1->PushBack(NodePtr($2));
        $$ = $1;
    }
    ;

external_declaration
    : function_definition { $$ = $1; }
    | function_declaration { $$ = $1; }
    | global_declaration { $$ = $1; }
    | typedef_declaration { $$ = $1; }
    | enum_declaration { $$ = $1; }
    ;

function_definition
    : type_specifier IDENTIFIER '(' parameter_list_opt ')' compound_statement {
        $$ = new FunctionDefinition(
            $1,
            NodePtr(new Identifier(std::move(*$2))),
            NodePtr($4),
            NodePtr($6)
        );
        delete $2;
    }
    ;

function_declaration
    : type_specifier IDENTIFIER '(' parameter_list_opt ')' ';' {
        $$ = new FunctionDeclaration(
            $1,
            std::move(*$2),
            NodePtr($4)
        );
        delete $2;
    }
    ;

global_declaration
    : type_specifier IDENTIFIER ';' {
        $$ = new GlobalDeclaration($1, std::move(*$2), nullptr);
        delete $2;
    }
    | type_specifier IDENTIFIER '=' INT_CONSTANT ';' {
        $$ = new GlobalDeclaration($1, std::move(*$2), NodePtr(new IntConstant($4)));
        delete $2;
    }
    | type_specifier IDENTIFIER '[' INT_CONSTANT ']' ';' {
        $$ = new GlobalArrayDeclaration(std::move(*$2), $4);
        delete $2;
    }
    ;

typedef_declaration
    : TYPEDEF type_specifier IDENTIFIER ';' {
        AddTypedefName(*$3, $2, false);
        $$ = new TypedefDeclaration($2, std::move(*$3), false);
        delete $3;
    }
    | TYPEDEF type_specifier '*' IDENTIFIER ';' {
        AddTypedefName(*$4, $2, true);
        $$ = new TypedefDeclaration($2, std::move(*$4), true);
        delete $4;
    }
    ;

enum_declaration
    : ENUM IDENTIFIER '{' { g_enum_next_value = 0; } enumerator_list '}' ';' {
        delete $2;
        $$ = new EnumDeclaration();
    }
    | ENUM '{' { g_enum_next_value = 0; } enumerator_list '}' ';' {
        $$ = new EnumDeclaration();
    }
    ;

enumerator_list
    : enumerator { $$ = nullptr; }
    | enumerator_list ',' enumerator { $$ = nullptr; }
    ;

enumerator
    : IDENTIFIER {
        AddEnumConstant(*$1, g_enum_next_value++);
        $$ = nullptr;
        delete $1;
    }
    | IDENTIFIER '=' INT_CONSTANT {
        AddEnumConstant(*$1, $3);
        g_enum_next_value = $3 + 1;
        $$ = nullptr;
        delete $1;
    }
    ;

declaration_specifiers
    : type_specifier { $$ = $1; }
    | EXTERN type_specifier { $$ = $2; }
    ;

type_specifier
    : CHAR { $$ = TypeSpecifier::CHAR; }
    | INT { $$ = TypeSpecifier::INT; }
    | VOID { $$ = TypeSpecifier::VOID; }
    | FLOAT { $$ = TypeSpecifier::FLOAT; }
    | DOUBLE { $$ = TypeSpecifier::DOUBLE; }
    | UNSIGNED { $$ = TypeSpecifier::INT; }
    | UNSIGNED INT { $$ = TypeSpecifier::INT; }
    | TYPE_NAME {
        $$ = GetTypedefType(*$1);
        delete $1;
    }
    ;

declaration
    : type_specifier IDENTIFIER ';' {
        $$ = new Declaration($1, std::move(*$2), nullptr);
        delete $2;
    }
    | type_specifier IDENTIFIER '=' expression ';' {
        $$ = new Declaration($1, std::move(*$2), NodePtr($4));
        delete $2;
    }
    | type_specifier IDENTIFIER '[' INT_CONSTANT ']' ';' {
        $$ = new ArrayDeclaration(std::move(*$2), $4);
        delete $2;
    }
    | type_specifier '*' IDENTIFIER ';' {
        $$ = new Declaration($1, std::move(*$3), nullptr, true);
        delete $3;
    }
    | type_specifier '*' IDENTIFIER '=' expression ';' {
        $$ = new Declaration($1, std::move(*$3), NodePtr($5), true);
        delete $3;
    }
    | TYPE_NAME IDENTIFIER ';' {
        $$ = new Declaration(GetTypedefType(*$1), std::move(*$2), nullptr, IsTypedefPointer(*$1));
        delete $1;
        delete $2;
    }
    | TYPE_NAME IDENTIFIER '=' expression ';' {
        $$ = new Declaration(GetTypedefType(*$1), std::move(*$2), NodePtr($4), IsTypedefPointer(*$1));
        delete $1;
        delete $2;
    }
    ;

statement
    : jump_statement { $$ = $1; }
    | compound_statement { $$ = $1; }
    | switch_statement { $$ = $1; }
    | labeled_statement { $$ = $1; }
    | expression ';' { $$ = $1; }
    | ';' { $$ = nullptr; }
    | IF '(' expression ')' statement {
        $$ = new IfStatement(NodePtr($3), NodePtr($5), nullptr);
    }
    | IF '(' expression ')' statement ELSE statement {
        $$ = new IfStatement(NodePtr($3), NodePtr($5), NodePtr($7));
    }
    | WHILE '(' expression ')' statement {
        $$ = new WhileStatement(NodePtr($3), NodePtr($5));
    }
    | FOR '(' for_init_opt expression_opt ';' expression_opt ')' statement {
        $$ = new ForStatement(NodePtr($3), NodePtr($4), NodePtr($6), NodePtr($8));
    }
    | BREAK ';' {
        $$ = new BreakStatement();
    }
    | CONTINUE ';' {
        $$ = new ContinueStatement();
    }
    ;

switch_statement
    : SWITCH '(' expression ')' statement {
        $$ = new SwitchStatement(NodePtr($3), NodePtr($5));
    }
    ;

labeled_statement
    : CASE INT_CONSTANT ':' statement {
        $$ = new CaseStatement($2, NodePtr($4));
    }
    | DEFAULT ':' statement {
        $$ = new DefaultStatement(NodePtr($3));
    }
    ;

compound_statement
    : '{' '}' {
        $$ = new CompoundStatement(nullptr);
    }
    | '{' block_item_list '}' {
        $$ = new CompoundStatement(NodePtr($2));
    }
    ;

block_item
    : statement { $$ = $1; }
    | declaration { $$ = $1; }
    | typedef_declaration { $$ = $1; }
    | enum_declaration { $$ = $1; }
    ;

block_item_list
    : block_item {
        if ($1 != nullptr) {
            $$ = new NodeList(NodePtr($1));
        } else {
            $$ = new NodeList(nullptr);
        }
    }
    | block_item_list block_item {
        if ($2 != nullptr) {
            $1->PushBack(NodePtr($2));
        }
        $$ = $1;
    }
    ;

jump_statement
    : RETURN ';' {
        $$ = new ReturnStatement(nullptr);
    }
    | RETURN expression ';' {
        $$ = new ReturnStatement(NodePtr($2));
    }
    ;

pointer_dereference
    : '*' IDENTIFIER {
        $$ = new Dereference(std::move(*$2));
        delete $2;
    }
    | '*' '(' IDENTIFIER '+' expression ')' {
        $$ = new ArrayAccess(std::move(*$3), NodePtr($5));
        delete $3;
    }
    ;

array_access
    : IDENTIFIER '[' expression ']' {
        $$ = new ArrayAccess(std::move(*$1), NodePtr($3));
        delete $1;
    }
    ;

sizeof_expression
    : SIZEOF '(' type_specifier ')' {
        $$ = new SizeOfType($3);
    }
    | SIZEOF '(' IDENTIFIER ')' {
        $$ = new SizeOfIdentifier(std::move(*$3));
        delete $3;
    }
    ;

primary_expression
    : INT_CONSTANT {
        $$ = new IntConstant($1);
    }
    | FLOAT_CONSTANT {
        $$ = new FloatConstant($1);
    }
    | IDENTIFIER {
        $$ = new Identifier(std::move(*$1));
        delete $1;
    }
    | array_access {
        $$ = $1;
    }
    | pointer_dereference {
        $$ = $1;
    }
    | sizeof_expression {
        $$ = $1;
    }
    | '(' expression ')' {
        $$ = $2;
    }
    ;

postfix_expression
    : primary_expression { $$ = $1; }
    | IDENTIFIER '(' argument_expression_list_opt ')' {
        $$ = new FunctionCall(std::move(*$1), NodePtr($3));
        delete $1;
    }
    | IDENTIFIER INC_OP {
        $$ = new Assignment(*$1, NodePtr(new BinaryOp(BinaryOpType::Add, NodePtr(new Identifier(*$1)), NodePtr(new IntConstant(1)))));
        delete $1;
    }
    | IDENTIFIER DEC_OP {
        $$ = new Assignment(*$1, NodePtr(new BinaryOp(BinaryOpType::Sub, NodePtr(new Identifier(*$1)), NodePtr(new IntConstant(1)))));
        delete $1;
    }
    ;

unary_expression
    : postfix_expression { $$ = $1; }
    | INC_OP IDENTIFIER {
        $$ = new Assignment(*$2, NodePtr(new BinaryOp(BinaryOpType::Add, NodePtr(new Identifier(*$2)), NodePtr(new IntConstant(1)))));
        delete $2;
    }
    | DEC_OP IDENTIFIER {
        $$ = new Assignment(*$2, NodePtr(new BinaryOp(BinaryOpType::Sub, NodePtr(new Identifier(*$2)), NodePtr(new IntConstant(1)))));
        delete $2;
    }
    | '-' unary_expression %prec UMINUS {
        $$ = new BinaryOp(BinaryOpType::Sub,
                          NodePtr(new IntConstant(0)),
                          NodePtr($2));
    }
    | '!' unary_expression {
        $$ = new BinaryOp(BinaryOpType::Equal,
                          NodePtr($2),
                          NodePtr(new IntConstant(0)));
    }
    | '~' unary_expression {
        $$ = new BinaryOp(BinaryOpType::BitwiseXor,
                          NodePtr($2),
                          NodePtr(new IntConstant(-1)));
    }
    | '&' IDENTIFIER {
        $$ = new AddressOf(std::move(*$2));
        delete $2;
    }
    ;

cast_expression
    : unary_expression { $$ = $1; }
    ;

multiplicative_expression
    : cast_expression { $$ = $1; }
    | multiplicative_expression '*' cast_expression {
        $$ = new BinaryOp(BinaryOpType::Mul, NodePtr($1), NodePtr($3));
    }
    | multiplicative_expression '/' cast_expression {
        $$ = new BinaryOp(BinaryOpType::Div, NodePtr($1), NodePtr($3));
    }
    | multiplicative_expression '%' cast_expression {
        $$ = new BinaryOp(BinaryOpType::Mod, NodePtr($1), NodePtr($3));
    }
    ;

additive_expression
    : multiplicative_expression { $$ = $1; }
    | additive_expression '+' multiplicative_expression {
        $$ = new BinaryOp(BinaryOpType::Add, NodePtr($1), NodePtr($3));
    }
    | additive_expression '-' multiplicative_expression {
        $$ = new BinaryOp(BinaryOpType::Sub, NodePtr($1), NodePtr($3));
    }
    ;

shift_expression
    : additive_expression { $$ = $1; }
    | shift_expression LEFT_OP additive_expression {
        $$ = new BinaryOp(BinaryOpType::ShiftLeft, NodePtr($1), NodePtr($3));
    }
    | shift_expression RIGHT_OP additive_expression {
        $$ = new BinaryOp(BinaryOpType::ShiftRight, NodePtr($1), NodePtr($3));
    }
    ;

relational_expression
    : shift_expression { $$ = $1; }
    | relational_expression '<' shift_expression {
        $$ = new BinaryOp(BinaryOpType::LessThan, NodePtr($1), NodePtr($3));
    }
    | relational_expression '>' shift_expression {
        $$ = new BinaryOp(BinaryOpType::GreaterThan, NodePtr($1), NodePtr($3));
    }
    | relational_expression LE_OP shift_expression {
        $$ = new BinaryOp(BinaryOpType::LessEqual, NodePtr($1), NodePtr($3));
    }
    | relational_expression GE_OP shift_expression {
        $$ = new BinaryOp(BinaryOpType::GreaterEqual, NodePtr($1), NodePtr($3));
    }
    ;

equality_expression
    : relational_expression { $$ = $1; }
    | equality_expression EQ_OP relational_expression {
        $$ = new BinaryOp(BinaryOpType::Equal, NodePtr($1), NodePtr($3));
    }
    | equality_expression NE_OP relational_expression {
        $$ = new BinaryOp(BinaryOpType::NotEqual, NodePtr($1), NodePtr($3));
    }
    ;

and_expression
    : equality_expression { $$ = $1; }
    | and_expression '&' equality_expression {
        $$ = new BinaryOp(BinaryOpType::BitwiseAnd, NodePtr($1), NodePtr($3));
    }
    ;

exclusive_or_expression
    : and_expression { $$ = $1; }
    | exclusive_or_expression '^' and_expression {
        $$ = new BinaryOp(BinaryOpType::BitwiseXor, NodePtr($1), NodePtr($3));
    }
    ;

inclusive_or_expression
    : exclusive_or_expression { $$ = $1; }
    | inclusive_or_expression '|' exclusive_or_expression {
        $$ = new BinaryOp(BinaryOpType::BitwiseOr, NodePtr($1), NodePtr($3));
    }
    ;

logical_and_expression
    : inclusive_or_expression { $$ = $1; }
    | logical_and_expression AND_OP inclusive_or_expression {
        $$ = new BinaryOp(BinaryOpType::LogicalAnd, NodePtr($1), NodePtr($3));
    }
    ;

logical_or_expression
    : logical_and_expression { $$ = $1; }
    | logical_or_expression OR_OP logical_and_expression {
        $$ = new BinaryOp(BinaryOpType::LogicalOr, NodePtr($1), NodePtr($3));
    }
    ;

conditional_expression
    : logical_or_expression { $$ = $1; }
    ;

assignment_expression
    : conditional_expression { $$ = $1; }
    | IDENTIFIER '=' assignment_expression {
        $$ = new Assignment(std::move(*$1), NodePtr($3));
        delete $1;
    }
    | IDENTIFIER ADD_ASSIGN assignment_expression {
        std::string name = *$1;
        $$ = new Assignment(
            name,
            NodePtr(new BinaryOp(
                BinaryOpType::Add,
                NodePtr(new Identifier(name)),
                NodePtr($3)
            ))
        );
        delete $1;
    }
    | IDENTIFIER SUB_ASSIGN assignment_expression {
        std::string name = *$1;
        $$ = new Assignment(
            name,
            NodePtr(new BinaryOp(
                BinaryOpType::Sub,
                NodePtr(new Identifier(name)),
                NodePtr($3)
            ))
        );
        delete $1;
    }
    | IDENTIFIER '[' expression ']' '=' assignment_expression {
        $$ = new ArrayAssignment(std::move(*$1), NodePtr($3), NodePtr($6));
        delete $1;
    }
    | '*' IDENTIFIER '=' assignment_expression {
        $$ = new PointerAssignment(std::move(*$2), NodePtr($4));
        delete $2;
    }
    ;

expression
    : assignment_expression { $$ = $1; }
    ;

expression_opt
    : expression { $$ = $1; }
    | { $$ = nullptr; }
    ;

for_init_opt
    : expression ';' { $$ = $1; }
    | declaration { $$ = $1; }
    | ';' { $$ = nullptr; }
    ;

parameter_list_opt
    : parameter_list { $$ = $1; }
    | VOID { $$ = nullptr; }
    | { $$ = nullptr; }
    ;

parameter_list
    : type_specifier IDENTIFIER {
        $$ = new ParameterList($1, std::move(*$2), false);
        delete $2;
    }
    | type_specifier '*' IDENTIFIER {
        $$ = new ParameterList($1, std::move(*$3), true);
        delete $3;
    }
    | TYPE_NAME IDENTIFIER {
        $$ = new ParameterList(GetTypedefType(*$1), std::move(*$2), IsTypedefPointer(*$1));
        delete $1;
        delete $2;
    }
    | parameter_list ',' type_specifier IDENTIFIER {
        static_cast<ParameterList*>($1)->AddParameter($3, std::move(*$4), false);
        delete $4;
        $$ = $1;
    }
    | parameter_list ',' type_specifier '*' IDENTIFIER {
        static_cast<ParameterList*>($1)->AddParameter($3, std::move(*$5), true);
        delete $5;
        $$ = $1;
    }
    | parameter_list ',' TYPE_NAME IDENTIFIER {
        static_cast<ParameterList*>($1)->AddParameter(GetTypedefType(*$3), std::move(*$4), IsTypedefPointer(*$3));
        delete $3;
        delete $4;
        $$ = $1;
    }
    ;

argument_expression_list_opt
    : argument_expression_list { $$ = $1; }
    | { $$ = nullptr; }
    ;

argument_expression_list
    : assignment_expression {
        $$ = new ArgumentList(NodePtr($1));
    }
    | argument_expression_list ',' assignment_expression {
        static_cast<ArgumentList*>($1)->AddArgument(NodePtr($3));
        $$ = $1;
    }
    ;

%%

void yyerror(const char *s)
{
  std::cerr << "Error: " << s << " at line " << yylineno;
  std::cerr << " near '" << yytext << "'" << std::endl;
  std::exit(1);
}

Node* g_root;

NodePtr ParseAST(std::string file_name)
{
  yyin = fopen(file_name.c_str(), "r");
  if (yyin == nullptr) {
    std::cerr << "Couldn't open input file: " << file_name << std::endl;
    std::exit(1);
  }

  g_root = nullptr;
  yyparse();

  fclose(yyin);
  yylex_destroy();

  return NodePtr(g_root);
}
