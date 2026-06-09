#include <iostream>
#include <cstdlib>
//#include <list> #include <array>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <print>
using namespace std;
vector<string> split(const string& str, char delimiter);
void defineAst(string outputDir, string baseName, vector<string> types);
vector<string> split(const string& str);
void defineType(PrintWriter writer, string baseName, string className, string feildList);
void GenerateAst(string args){ //throw IOException{
	if (args.length() != 1){
		cerr<<"Usage: generate_ast <output directory> \n";
		std::exit(64);
	};
	string outputDir;
	outputDir = args[0];

	defineAst(outputDir, "Expr", vector<string>{
		"Binary    :  Expr left, Token operator, Expr right",
		"Grouping  :  Expr expression",
		"Literal   :  Object value",
		"Unary     :  Token operator, Expr right"
	}
	);
};


void defineAst(string outputDir, string baseName, vector<string> types){ //throws IOException
	string path = outputDir + "/" + baseName + ".hpp";
	std::ofstream writer(outputDir);

	writer<<("#include <craftinginterpreters.lox>");
	writer<<("\n");
	writer<<("include <vector>");
	writer<<("\n");
	writer<<("abstract class " + baseName + " {");
	for (string type : types){
		string className = type.split(":")[0].trim();
		string fields = type.split(":")[1].trim();
		defineType(writer, baseName, className, fields);
	}
	writer<<("}");
	writer.close();

}

void defineType(PrintWriter writer, string baseName, string className, string feildList){
	writer.println(" staric class" + className + " extends" + baseName + " {");

	//constructor
	writer.println("    " + className + "(" + feildList + ") {");

	//store parameters in fields
	vector<string> fields = fieldList.split(", ");
	for (string field: fields){
		string name = field.split(" ")[1];
		writer.println("    this." + name + " = " + name + ";");
	}
	writer.println("    }");

	//Fields
	writer.println();
	for (string field : fields){
		writer.println("    final " + field + ";");
	}

	writer.println("  }");
}














vector<string> split(const string& str, char delimiter){
	vector<string> result;
	stringstream ss(str);
	string token;

	while(getline(ss, token, delimiter)){
		result.push_back(token);
	}
	return result;
}
vector<string> split(const string& str){
	vector<string> result;
	stringstream ss(str);
	string token;

	while(getline(ss, token)){
		result.push_back(token);
	}
	return result;



}
