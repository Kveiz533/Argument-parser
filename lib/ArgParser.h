#pragma once
#include "Arguments.h"
  
namespace ArgumentParser {

class ArgParser {
    public:
        ArgParser(std::string name);
        ~ArgParser();

        void AddArgument(std::string key, std::string value);
        bool Parse(std::vector<std::string> array);
        bool Parse(int argc, char **argv);

        bool CombinedFlags(std::string key);
        bool MinCountMultiValue();

        ArgParser& AddStringArgument(const char &short_name = '\0', const std::string &long_name = "", const std::string &description = ""); 
        ArgParser& AddStringArgument(const std::string &long_name = "", const std::string &description = ""); 

        ArgParser& AddIntArgument(const char &short_name = '\0', const std::string &long_name = "", const std::string &description = "");
        ArgParser& AddIntArgument(const std::string &long_name = "", const std::string &description = "");

        ArgParser& AddFlag(const char &short_name = '\0', const std::string &long_name = "", const std::string &description = "");
        ArgParser& AddFlag(const std::string &long_name = "", const std::string &description = "");

        ArgParser& AddHelp(const char &short_name = '\0', const std::string &long_name = "", const std::string &description = "");
        ArgParser& AddHelp(const std::string &long_name = "", const std::string &description = "");

        ArgParser& MultiValue(size_t min_args_count = 0);
        ArgParser& Positional();

        ArgParser& StoreValue(std::string &value);
        ArgParser& StoreValue(int &value);
        ArgParser& StoreValue(bool &value);

        ArgParser& StoreValues(std::vector<std::string> &value);
        ArgParser& StoreValues(std::vector<int> &value);
        ArgParser& StoreValues(std::vector<bool> &value);

        ArgParser& Default(const char *value);
        ArgParser& Default(const int &value);
        ArgParser& Default(const bool &value);

        std::string GetStringValue(const std::string value, const int ind = -1);
        int GetIntValue(const std::string value, const int ind = -1);
        bool GetFlag(const std::string value, const int ind = -1);

        bool Help();
        std::string HelpDescription();
        void MakeHelp(const std::string &short_name, const std::string &long_name, const std::string &description, std::string type);

    private:
        std::string name_;
        const char KNullShorName_ = '\0';
        const int KSearchNotInVector_ = -1;

        std::string current_key_ = "";
        std::string positional_ = "";
        std::unordered_map<std::string, Argument*> ref_arguments_;

        HelpArgument help_;
        bool wrong_argument_ = false;

    };

}; 