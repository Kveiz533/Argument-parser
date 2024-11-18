#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
  
namespace ArgumentParser {

class ArgParser {
    public:

    ArgParser(std::string name);
    ~ArgParser();

    void AddArgument(int type, std::string key, std::string value);
    bool Parse(std::vector<std::string> array);
    bool Parse(int argc, char **argv);

    int CheckType(std::string &arg);
    bool IsMulti(std::string key);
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

    bool Help();
    std::string HelpDescription();

    ArgParser& Default(const char *value);
    ArgParser& Default(const int &value);
    ArgParser& Default(const bool &value);

    std::string GetStringValue(const std::string value, const int ind = -1);
    int GetIntValue(const std::string value, const int ind = -1);
    bool GetFlag(const std::string value, const int ind = -1);

    void MakeHelp(const std::string &short_name, const std::string &long_name, const std::string &description, std::string type);

    private:
        struct Node_string {
            std::vector<std::string> str_lst;
            std::vector<std::string> *str_lst_ref = &str_lst;
            std::string str;  
            std::string *str_ref = &str;
            bool is_initilized = false;
        };

        struct Node_int {
            std::vector<int> num_lst;
            std::vector<int> *num_lst_ref = &num_lst;
            int num;  
            int *num_ref = &num;
            bool is_initilized = false;
        };

        struct Node_bool {
            std::vector<bool> flag_lst;
            std::vector<bool> *flag_lst_ref = &flag_lst;
            bool flag = true;  
            bool *flag_ref = &flag;
            bool is_initilized = true;
        };

        struct Node {
            std::string short_name = "";
            std::string long_name = "";
            std::string description = "";
            std::string dft = "";
            std::string type = "";
        };

        std::string name_;
        const char KNullShorName_ = '\0';
        const int KSearchNotInVector_ = -1;

        std::vector<std::string> current_key_;
        std::string positional_ = "";

        std::string first_string_help_descr_ = "";
        std::string last_string_help_descr_ = "";

        std::unordered_map<std::string, Node_string*> ref_val_string_;
        std::unordered_map<std::string, Node_int*> ref_val_int_;
        std::unordered_map<std::string, Node_bool*> ref_val_bool_;    
        std::unordered_map<std::string, size_t> multi_value_;

        std::vector<Node> help_array_;
        std::vector<std::string> ref_val_help_;
        bool help_is_initialized_ = false;
        bool help_is_added_ = false;
        bool wrong_argument_ = false;

    };

}; 