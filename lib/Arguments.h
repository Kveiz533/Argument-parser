#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>


namespace ArgumentParser {

    class Argument {
        public:
            bool is_initilized = false;
            bool is_multivalue = false;
            size_t mincount = 0;
            std::string description = "";
            virtual std::string ReturnType();
    };


    class StringArgument : public Argument {
        public:
            std::vector<std::string> str_lst;
            std::vector<std::string> *str_lst_ref = &str_lst;
            std::string str;  
            std::string *str_ref = &str;
            std::string ReturnType() override;
    };

    class IntArgument : public Argument {
        public:
            std::vector<int> num_lst;
            std::vector<int> *num_lst_ref = &num_lst;
            int num;  
            int *num_ref = &num;
            std::string ReturnType() override;
    };


    class FlagArgument : public Argument {
        public:
            std::vector<bool> flag_lst;
            std::vector<bool> *flag_lst_ref = &flag_lst;
            bool flag = false;  
            bool *flag_ref = &flag;
            std::string ReturnType() override;
    };
    
    class HelpArgument : public Argument {
        public:
            struct Node {
                std::string short_name = "";
                std::string long_name = "";
                std::string description = "";
                std::string dft = "";
                std::string type = "";
            };

            std::string short_name = "";
            std::string long_name = "";
            std::string description = "";
            bool help_is_initialized = false;
            bool help_is_added = false;
            std::string first_string_help_desc = "";
            std::string last_string_help_desc = "";
            std::vector<Node> help_array;
            std::string ReturnType() override;
    };
}; 