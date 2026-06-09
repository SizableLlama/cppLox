#include <vector>
#include <iostream>
//#include <iterator>
#include <string>
#include <filesystem>
#include <fstream>
//#include "TokenType.hpp"
#include "LoxToken.hpp"
#include "LoxScanner.hpp"
using namespace std;
void runFile(std::string path);
void runPrompt();
void run(std::string source);
void report(int line, std::string where, std::string message);
void error(int line, std::string message);

//This isn't supposed to be here, but it works for now.
bool hadError = false;
//class Lox{
//	//bool hadError = false;
//	public:
//		void main(std::string &args){
//			if(args.length() > 1){
//				cout<<"Usage CPlox [script]";
//				//There was to be something called "end" here
//			}else if(args.length()==1){
//				runFile(&args[0]);
//			}else{
//				runPrompt();
//			}
//		}
//};
int main(int argc, char* argv[]) {
	if(argc>2){
		cout<<"Usage: CPlox [script]";
		return 1;
	}else if(argc==2){
		runFile(argv[1]);
	}else{
		runPrompt();
	}
	return 0;
}
//This part was made by gemini. I wasn't expecting so much from here:

void run(const std::string source);

void runFile(const std::string path){
	auto fileSize = std::filesystem::file_size(path);

	std::ifstream file(path, std::ios::binary);
	if (!file.is_open()){
		std::cerr<<"Could not open file: " << path << "\n";
		std::exit(74);
	}

	std::string source(fileSize, '\0');
	file.read(&source[0], fileSize);

	run(source);

	if(hadError) std::exit(65);
}
//To here^

void runPrompt(){
	std::string line;
	hadError = false;

	for(;;){
		std::cout<< "> ";
		if(!std::getline(std::cin, line)) break;

		run(line);
	}
}

void run(std::string source){
	Scanner scanner =  Scanner(source);
	//previously, it was vector<Token> wich I don't think works.
	vector<Token> tokens; scanner.scanTokens();

	for(const Token& token : tokens){
		std::cout<<token.toString();
	}
}

void report(int line, std::string where, std::string message){
	cerr<<"[line ]"<<line<< "] Error"<<where<<": "<<message;
	hadError=true;
}

void error(int line, std::string message){
	report(line, "", message);
}

