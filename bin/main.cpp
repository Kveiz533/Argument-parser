#include <functional>
#include <lib/ArgParser.h>

#include <iostream>
#include <numeric>
#include <sstream>
#include <fstream>


struct Options {
    bool sum = false;
    bool mult = false;
};

std::vector<std::string> SplitString(const std::string& str) {
    std::istringstream iss(str);

    return {std::istream_iterator<std::string>(iss), std::istream_iterator<std::string>()};
}

int main(int argc, char** argv) {
    Options opt;
    std::vector<int> values;

    ArgumentParser::ArgParser parser("My Parser");
    parser.AddHelp('h', "help", "Some Description about program");
    parser.AddStringArgument('i', "input", "File path for input file").MultiValue(1);
    parser.AddFlag('s', "flag1", "Use some logic").Default(true);
    parser.AddFlag('p', "flag2", "Use some logic");
    parser.AddIntArgument("number", "Some Number");


    parser.Parse(SplitString("app --help"));

    std::cout << parser.HelpDescription();

    // ArgumentParser::ArgParser parser("Program");
    // parser.AddIntArgument("N").MultiValue(3).Positional().StoreValues(values);
    // parser.AddStringArgument("M").Default("BLA-BLA-BLA");
    // parser.AddFlag("sum", "add args").StoreValue(opt.sum);
    // parser.AddFlag("mult", "multiply args").StoreValue(opt.mult);
    // parser.AddHelp('h', "help", "Program accumulate arguments");

    // if(!parser.Parse(argc, argv)) {
    //     std::cout << "Wrong argument" << std::endl;
    //     std::cout << parser.HelpDescription() << std::endl;
    //     // return 1;
    // }

    // if(parser.Help()) {
    //     std::cout << parser.HelpDescription() << std::endl;
    //     // return 0;
    // }

    // if(opt.sum) {
    //     std::cout << "Result: " << std::accumulate(values.begin(), values.end(), 0) << std::endl;
    // } else if(opt.mult) {
    //     std::cout << "Result: " << std::accumulate(values.begin(), values.end(), 1, std::multiplies<int>()) << std::endl;
    // } else {
    //     std::cout << "No one options had chosen" << std::endl;
    //     std::cout << parser.HelpDescription();
    //     // return 1;
    // }

    // return 0;

}