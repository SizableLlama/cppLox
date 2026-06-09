#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <iterator>
#include <map>
#include <any>
//I'm unsure if these files actually have to be referenced, but I have for now atleast.
#include "LoxToken.hpp"
#include "TokenType.hpp"
using namespace std;

class Scanner final{
		private:
		std::string source;
		//I changed the below from array to vector.
		//called arrayList[]
		std::vector<Token> tokens;
		int start = 0;
		int current = 0;
		int line = 1;
	public:
		Scanner(string source){
			this->source = source;
		}
	public:
		bool match(char expected);
		char advance();
		bool isAtEnd();
		bool isDigit(char c);
		void number();
		void identifier();
		bool isAlpha(char c);
		char peek();
		bool isAlphaNumeric(char c);
		void addToken(TokenType type, std::any literal);
		void addToken(TokenType type);
		std::vector<Token> scanTokens();
		void scanToken();
		char peekNext();
		void String();

	
	private:
		map<string, TokenType> keywords={
		
			{"and", AND},
			{"class", CLASS},
			{"else", ELSE},
			{"false", FALSE},
			{"for", FOR},
			{"fun", FUN},
			{"if", IF},
			{"nil", NIL},
			{"or", OR},
			{"print", PRINT},
			{"return", RETURN},
			{"super", SUPER},
			{"this", THIS},
			{"true", TRUE},
			{"var", VAR},
			{"while", WHILE}
		};
		

};



std::vector<Token> Scanner::scanTokens(){
	while(!isAtEnd()){
		//We are at the beggining of the next lexeme.
		start = current;
		
		scanToken();
	}
	
	tokens.push_back(Token(END_OF_FILE, "", std::any{}, line));
	return tokens;
};

void Scanner::scanToken(){
	char c = advance();
	switch(c){
		case '(': addToken(LEFT_PAREN); break;
		case ')': addToken(RIGHT_PAREN); break;
      		case '{': addToken(LEFT_BRACE); break;
      		case '}': addToken(RIGHT_BRACE); break;
      		case ',': addToken(COMMA); break;
      		case '.': addToken(DOT); break;
      		case '-': addToken(MINUS); break;
      		case '+': addToken(PLUS); break;
      		case ';': addToken(SEMICOLON); break;
      		case '*': addToken(STAR); break;
		case '!':
			  addToken(match('=') ? BANG_EQUAL : BANG);
			  break;
		case '=':
			  addToken(match('=') ? LESS_EQAUL : EQUAL);
			  break;
		case '<':
			  addToken(match('=') ? LESS_EQAUL : LESS);
			  break;
		case '>':
			  addToken(match('=') ? GREATER_EQUAL : GREATER);
			  break;
		case '/':
			  if (match('/')){
				  //A comment goes to the end of the line.
				  while (peek() != '\n' && !isAtEnd()) advance();
			  }else{
				  addToken(SLASH);
			  }
			  break;

			  if (match('*')){
				  while(peek() != '*' && peekNext() != '/') advance();
			  }

		case ' ':
		case '\r':
		case '\t':
			  //Ignore whitespace.
			  break;

		case '\n':
			  line++;
			  break;
		case '"': string(); break;


		default:
			  if (isDigit(c)){
				  number();
			  }else if (isAlpha(c)){
				  identifier();
			  }else{
				  //Lox.error(line, "Unexpected character.")
				  std::cerr<<line<<"Uncexpected character.\n";
			  }
			  break;
	}
}

void Scanner::identifier(){
	while (isAlphaNumeric(peek())) advance();

	string text = source.substr(start, current - start);
	auto it = keywords.find(text);
	TokenType type = (it != keywords.end()) ? it->second : IDENTIFIER;

	addToken(type);
}

void Scanner::number(){
	while (isDigit(peek())) advance();

	//Look for a fractional part.
	if (peek() == '.' && isDigit(peekNext())){
		//Consume the '.'
		advance();

		while (isDigit(peek())) advance();
	}
	//parseDouble() accepts a string, and returns a double---what is in the string.
	addToken(NUMBER, static_cast<string>(source.substr(start,current)));
}

void Scanner::String(){
	while (peek() !='"' && !isAtEnd()){
		if (peek() == '\n') line++;
		advance();
	}

	if (isAtEnd()){
		//Replacing Lox.error()
		std::cerr<<line<< "Unterminated string.";
		return;
	}
	//The closing ".
	advance();

	//Trim the surrounding quotes.
	std::string value = source.substr(start + 1, current - 1);
	addToken(STRING, value);

}


//removed reference to expected.
bool Scanner::match(char expected){
	if (isAtEnd()) return false;
	//Replacing charAt
	if (source.at(current) != expected) return false;

	current++;
	return true;
}

char Scanner::peek(){
	if(isAtEnd()) return '\0';
	return source.at(current);
}

char Scanner::peekNext(){
	if(current + 1 >= source.length()) return '\0';
	return source.at(current + 1);
}

bool Scanner::isAlpha(char c){
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool Scanner::isDigit(char c){
	return c>= '0' && c<= '9';
}

bool Scanner::isAlphaNumeric(char c){
	return isAlpha(c) || isDigit(c);
}

bool Scanner::isAtEnd(){
	return current >=source.length();
};

char Scanner::advance(){
	return source.at(current++);
}

void Scanner::addToken(TokenType type){
	std::any literal;
	addToken(type, literal);
}

void Scanner::addToken(TokenType type, std::any literal){
	std::string text = source.substr(start, current - start);
	tokens.push_back(Token(type, text, literal, line));
}

