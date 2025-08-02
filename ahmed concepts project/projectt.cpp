#include <iostream>
#include <sstream>   // for istringstream
#include <cctype>    // character classification utilities
#include <string>    // std::string class

// Character type identifiers
#define CHAR_LETTER 0
#define CHAR_DIGIT 1
#define CHAR_SYMBOL 99
#define CHAR_EOF 100

// Token types
#define TOKEN_INT     10
#define TOKEN_IDENT   11
#define TOKEN_ASSIGN  20
#define TOKEN_PLUS    21
#define TOKEN_MINUS   22
#define TOKEN_MUL     23
#define TOKEN_DIV     24
#define TOKEN_LPAREN  25
#define TOKEN_RPAREN  26

using namespace std;

// Shared state
int charCategory;
string tokenText;
char currentChar;
int currentToken;
istringstream source;

// Adds the current character to the token being built
void appendChar() {
    tokenText += currentChar;
}

// Reads the next character from input and classifies it
void readChar() {
    if (source.get(currentChar)) {
        if (isalpha(currentChar)) charCategory = CHAR_LETTER;
        else if (isdigit(currentChar)) charCategory = CHAR_DIGIT;
        else charCategory = CHAR_SYMBOL;
    } else {
        charCategory = CHAR_EOF;
    }
}

// Skips over whitespace characters
void skipWhitespace() {
    while (isspace(currentChar)) {
        readChar();
    }
}

// Determines the token based on a symbol character
int identifySymbol(char ch) {
    switch (ch) {
        case '(': appendChar(); return TOKEN_LPAREN;
        case ')': appendChar(); return TOKEN_RPAREN;
        case '+': appendChar(); return TOKEN_PLUS;
        case '-': appendChar(); return TOKEN_MINUS;
        case '*': appendChar(); return TOKEN_MUL;
        case '/': appendChar(); return TOKEN_DIV;
        case '=': appendChar(); return TOKEN_ASSIGN;
        default:  appendChar(); return CHAR_EOF;
    }
}

// Extracts the next token from the input
int getToken() {
    tokenText = "";
    skipWhitespace();

    switch (charCategory) {
        case CHAR_LETTER:
            appendChar();
            readChar();
            while (charCategory == CHAR_LETTER || charCategory == CHAR_DIGIT) {
                appendChar();
                readChar();
            }
            currentToken = TOKEN_IDENT;
            break;

        case CHAR_DIGIT:
            appendChar();
            readChar();
            while (charCategory == CHAR_DIGIT) {
                appendChar();
                readChar();
            }
            currentToken = TOKEN_INT;
            break;

        case CHAR_SYMBOL:
            currentToken = identifySymbol(currentChar);
            readChar();
            break;

        case CHAR_EOF:
            currentToken = CHAR_EOF;
            tokenText = "EOF";
            break;
    }

    cout << "Token: " << currentToken << ", Lexeme: " << tokenText << endl;
    return currentToken;
}

// Entry point
int main() {
    string input;

    cout << "Input an arithmetic expression: ";
    getline(cin, input);

    source.str(input);   // Load into stream
    source.clear();      // Reset state
    readChar();          // Initialize first character

    while (getToken() != CHAR_EOF);

    system("pause");     // Pause the program before exiting (Windows only)
    return 0;
}
