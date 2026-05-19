grammar SUCK;

// parser goes here


WS: [ \n\r\t]+ -> channel(HIDDEN);

COMMENT: LINE_COMMENT -> channel(HIDDEN)
        |BLOCK_COMMENT -> channel(HIDDEN);

STRING: '"' .*? '"';
CHAR: '\'' .? '\'';
INT: [0-9]+;
FLOAT: [0-9]* '.' [0-9]+;

ID: [a-zA-Z_] [a-zA-Z0-9_]*;

fragment LINE_COMMENT: '//' .*? '\n';
fragment BLOCK_COMMENT: '/*' .*? '*/';

ERROR: .;
