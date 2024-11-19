#include "Arguments.h"


namespace ArgumentParser {
    std::string Argument::ReturnType() {
        return "none";
    };

    std::string StringArgument::ReturnType() {
        return "string";
    };

    std::string IntArgument::ReturnType() {
        return "int";
    };

    std::string FlagArgument::ReturnType() {
        return "flag";
    };

    std::string HelpArgument::ReturnType() {
        return "help";
    };

};