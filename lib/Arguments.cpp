#include "Arguments.h"


namespace ArgumentParser {
    Argument::Argument(const char &short_name, const std::string &long_name, const std::string &description, const Type &type) : 
        short_name(short_name),
        long_name(long_name),
        description(description),
        type(type) {
    };


    Type Argument::ReturnType() {
        return type;
    }

    void HelpDescription::CreateNode(const char &short_name, const std::string &long_name, const std::string &description, Type type) {
        Node newNode;
        newNode.short_name = short_name;
        newNode.long_name = long_name;
        newNode.description = description;
        newNode.type = type;
        help_array.push_back(newNode);
    }


    std::string HelpDescription::CreateDescription(bool &help_is_added, std::unordered_map<std::string, Argument*> &ref_arguments, const std::string& name) {
        std::string res = name + "\n";

        if (!help_is_added) {
            return res;
        }
        res += first_string_help_descr + "\n";

        for (int i = 0; i < help_array.size(); ++i) {
            bool has_short_name = false;
            std::string cur_letter(1, help_array[i].short_name);
            if (help_array[i].short_name != '\0') {
                res += "-" + cur_letter + ",  ";
                has_short_name = true;
            } else {
                res += "     ";
            }

            res += "--" + help_array[i].long_name;

            if (help_array[i].description != "") {
                res += ",  " + help_array[i].description;
            }

            if (help_array[i].long_name != "" && ref_arguments[help_array[i].long_name]->is_multivalue) {
                res += " [repeated, min args = " + std::to_string(ref_arguments[help_array[i].long_name]->min_cnt) + "]";
            }

            if (help_array[i].default_value != "") {
                res += " [default = " + help_array[i].default_value + "]";
            }
            res += "\n";
        }

        res += "\n" + last_string_help_descr;
        return res;
    }

    void HelpArgument::FillHelpFields(const char &shrt_name, const std::string &lng_name, const std::string &descr) {
        if (shrt_name != '\0') {
            short_name = shrt_name;
            std::string cur_letter(1, short_name);
            help_descr.last_string_help_descr += "-" + cur_letter + ", ";
        }
        if (lng_name != "") {
            long_name = lng_name;
            help_descr.last_string_help_descr += "--" + lng_name;
        } 
        if (descr != "") {
            description = descr;
            help_descr.first_string_help_descr += descr + "\n";
        }
        help_descr.last_string_help_descr += " Display this help and exit\n";
        help_is_added = true;
        type = Type::kHelp;
    }
};