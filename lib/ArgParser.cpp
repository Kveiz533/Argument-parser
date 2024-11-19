#include "ArgParser.h"


namespace ArgumentParser {

    ArgParser::ArgParser(std::string name)
        : name_(name) {
    }

    ArgParser::~ArgParser() {
        for (int i = 0; i < help_.help_array.size(); i++) {
            if (help_.help_array[i].long_name != "") {
                delete ref_arguments_[help_.help_array[i].long_name];
            } else {
                delete ref_arguments_[help_.help_array[i].short_name];
            }
        }
    }

    void ArgParser::AddArgument(std::string key, std::string value) {
        std::string type = "";
        if (ref_arguments_.find(key) != ref_arguments_.end()) {
            type = ref_arguments_[key]->ReturnType();
        }
        if (help_.short_name == key || help_.long_name == key) {
            type = "help";
        }

        if (type == "string") {
            StringArgument *temp = dynamic_cast<StringArgument*>(ref_arguments_[key]);
            temp->is_initilized = true;
            if (temp->is_multivalue) {
                temp->str_lst_ref->push_back(value);
            } else {
                *temp->str_ref = value;
            }
        } else if (type == "int"){
            IntArgument *temp = dynamic_cast<IntArgument*>(ref_arguments_[key]);
            temp->is_initilized = true;
            if (temp->is_multivalue) {
                temp->num_lst_ref->push_back(std::stoi(value));
            } else {
                *temp->num_ref = std::stoi(value);
            }
        } else if (type == "flag") {
            FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[key]);
            ref_arguments_[key]->is_initilized = true;
            if (temp->is_multivalue) {
                temp->flag_lst_ref->push_back(true);
            } else {
                *temp->flag_ref = true;
            }
        } else if (type == "help") {
            help_.help_is_initialized = true;
        } else {
            wrong_argument_ = true;
        }
    }

    bool ArgParser::CombinedFlags(std::string key) {
        bool done = false;
        for (int i = 0; i < key.size(); i++) {
            std::string cur_letter (1, key[i]);
            if (ref_arguments_.find(cur_letter) != ref_arguments_.end() &&
                ref_arguments_[cur_letter]->ReturnType() == "flag") {
                FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[cur_letter]);
                temp->is_initilized = true;
                done = true;
                if (temp->is_multivalue) {
                    temp->flag_lst_ref->push_back(true);
                } else {
                    *temp->flag_ref = true;
                }
            }
        }
        return done;
    }

    bool ArgParser::Parse(std::vector <std::string> array) {
        for (int i = 1; i < array.size(); i++) {
            std::string arg = array[i];
            std::string value = arg;
            std::string key = positional_;
            int pos = 1;

            if (arg[0] == '-' && (arg[1] < '0' || arg[1] > '9')) {
                if (arg[1] == '-') {
                    pos = 2;
                }
                key = arg.substr(pos, std::min(arg.find('=') - pos, arg.size()));

                if (pos == 1) {
                    if (CombinedFlags(key)) {
                        continue;
                    }
                }

                if (ref_arguments_.find(key) !=  ref_arguments_.end() && ref_arguments_[key]->ReturnType() != "flag" &&
                    help_.long_name != key && help_.short_name != key) {
                    if (arg.find('=') < arg.size()) {
                        value = arg.substr(arg.find('=') + 1, arg.size());
                    } else {
                        value = array[i + 1];
                        ++i;
                    }
                }
            }
            AddArgument(key, value);
        }
        return (ArgParser::MinCountMultiValue() || help_.help_is_initialized) && !wrong_argument_;
    }

    bool ArgParser::Parse(int argc, char **argv) {
        std::vector<std::string> arguments;
        for (int i = 0; i < argc; i++) {
            arguments.push_back(argv[i]);
        }
        return Parse(arguments);
    }

    bool ArgParser::MinCountMultiValue() {
        for (auto elem: ref_arguments_) {
            if (!elem.second->is_initilized) {
                return false;
            }
            if (elem.second->is_multivalue) {
               std::string type = elem.second->ReturnType();
               if (type == "string") {
                    StringArgument *temp = dynamic_cast<StringArgument*>(elem.second); 
                    if ((*temp->str_lst_ref).size() < temp->mincount) {
                        return false;
                    }
               } else if (type == "int") {
                    IntArgument *temp = dynamic_cast<IntArgument*>(elem.second); 
                    if ((*temp->num_lst_ref).size() < temp->mincount) {
                        return false;
                    }

               } else if (type == "flag") {
                    FlagArgument *temp = dynamic_cast<FlagArgument*>(elem.second);
                    if ((*temp->flag_lst_ref).size() < temp->mincount) {
                        return false;
                    }
               }
            }
        }
        return true;
    }

    ArgParser& ArgParser::AddStringArgument(const char &short_name, const std::string &long_name, const std::string &description) {
        current_key_ = "";
        StringArgument* new_arg = new StringArgument;
        std::string cur_str(1, short_name);
        if (short_name != '\0') {
            ref_arguments_[cur_str] = new_arg;
            current_key_ = cur_str;
        } else {
            cur_str = "";
        }
        if (long_name != "") {
            ref_arguments_[long_name] = new_arg;
            current_key_ = long_name;
        } 
        new_arg->description = description;
        MakeHelp(cur_str, long_name, description, "=<string>");
        return *this;
    }
        
    ArgParser& ArgParser::AddStringArgument(const std::string &long_name, const std::string &description) {
        return AddStringArgument(KNullShorName_, long_name, description);
    }

    ArgParser& ArgParser::AddIntArgument(const char &short_name, const std::string &long_name, const std::string &description) {
        current_key_ = "";
        IntArgument* new_arg = new IntArgument;
        std::string cur_str(1, short_name);
        if (short_name != '\0') {
            ref_arguments_[cur_str] = new_arg;
            current_key_ = cur_str;
        } else {
            cur_str = "";
        }
        if (long_name != "") {
            ref_arguments_[long_name] = new_arg;
            current_key_ = long_name;
        } 
        new_arg->description = description;
        MakeHelp(cur_str, long_name, description, "=<int>");
        return *this;
    }
        
    ArgParser& ArgParser::AddIntArgument(const std::string &long_name, const std::string &description) {
        return AddIntArgument(KNullShorName_, long_name, description);
    }

    ArgParser& ArgParser::AddFlag(const char &short_name, const std::string &long_name, const std::string &description) {
        current_key_ = "";
        FlagArgument* new_arg = new FlagArgument;
        std::string cur_str(1, short_name);
        if (short_name != '\0') {
            ref_arguments_[cur_str] = new_arg;
            current_key_ = cur_str;
        } else {
            cur_str = "";
        }
        if (long_name != "") {
            ref_arguments_[long_name] = new_arg;
            current_key_ = long_name;
        } 
        new_arg->description = description;
        new_arg->is_initilized = true;
        MakeHelp(cur_str, long_name, description, "");
        return *this;
    }

    ArgParser& ArgParser::AddFlag(const std::string &long_name, const std::string &description) {
        return AddFlag(KNullShorName_, long_name, description);
    }
        
    ArgParser& ArgParser::AddHelp(const char &short_name, const std::string &long_name, const std::string &description) {
        if (short_name != '\0') {
            std::string cur_str(1, short_name);
            help_.short_name = cur_str;
            help_.last_string_help_desc += "-" + cur_str + ", ";
        }
        if (long_name != "") {
            help_.long_name = long_name;
            help_.last_string_help_desc += "--" + long_name;
        } 
        if (description != "") {
            help_.description = description;
            help_.first_string_help_desc += description + "\n";
        }
        help_.last_string_help_desc += " Display this help and exit\n";
        help_.help_is_added = true;
        return *this;
    }

    ArgParser& ArgParser::AddHelp(const std::string &long_name, const std::string &description) {
        return AddHelp(KNullShorName_, long_name, description);
    }

    ArgParser& ArgParser::MultiValue(size_t min_args_count) {
        ref_arguments_[current_key_]->is_multivalue = true;
        ref_arguments_[current_key_]->mincount = min_args_count;
        return *this;
    }

    ArgParser& ArgParser::StoreValue(std::string &value) {
        StringArgument *temp = dynamic_cast<StringArgument*>(ref_arguments_[current_key_]);
        temp->str_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValue(int &value) {
        IntArgument *temp = dynamic_cast<IntArgument*>(ref_arguments_[current_key_]);
        temp->num_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValue(bool &value) {
        FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[current_key_]);
        temp->flag_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValues(std::vector<std::string> &value) {
        StringArgument *temp = dynamic_cast<StringArgument*>(ref_arguments_[current_key_]);
        temp->str_lst_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValues(std::vector<int> &value) {
        IntArgument *temp = dynamic_cast<IntArgument*>(ref_arguments_[current_key_]);
        temp->num_lst_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValues(std::vector<bool> &value) {
        FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[current_key_]);
        temp->flag_lst_ref = &value;
        return *this;
    }

    std::string ArgParser::GetStringValue(const std::string value, const int ind) {
        StringArgument *temp = dynamic_cast<StringArgument*>(ref_arguments_[value]);
        if (ind == KSearchNotInVector_) {
            return *temp->str_ref;
        }
        return (*temp->str_lst_ref)[ind];
    }

    int ArgParser::GetIntValue(const std::string value, const int ind) {
        IntArgument *temp = dynamic_cast<IntArgument*>(ref_arguments_[value]);
        if (ind == KSearchNotInVector_) {
            return *temp->num_ref;
        }
        return (*temp->num_lst_ref)[ind];
    }
        
    bool ArgParser::GetFlag(const std::string value, const int ind) {
        FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[value]);
        if (ind == KSearchNotInVector_) {
            return *temp->flag_ref;
        }
        return (*temp->flag_lst_ref)[ind];
    }
        
    bool ArgParser::Help() {
        return help_.help_is_initialized;
    }
    
    void ArgParser::MakeHelp(const std::string &short_name, const std::string &long_name, const std::string &description, std::string type) {
        HelpArgument::Node newNode;
        newNode.short_name = short_name;
        newNode.long_name = long_name;
        newNode.description = description;
        newNode.type = type;
        help_.help_array.push_back(newNode);
    }
    
    std::string ArgParser::HelpDescription() {
        std::string res = name_ + "\n";

        if (!help_.help_is_added) {
            return res;
        }
        res += help_.first_string_help_desc + "\n";

        for (int i = 0; i < help_.help_array.size(); ++i) {
            bool has_short_name = false;
            bool has_long_name = false;
            if (help_.help_array[i].short_name != "") {
                res += "-" + help_.help_array[i].short_name;
                has_short_name = true;
            } else {
                res += "     ";
            }

            if (help_.help_array[i].long_name != "") {
                if (has_short_name) {
                    res += ",  ";
                }
                res += "--" + help_.help_array[i].long_name;
                has_long_name = true;
            } else {
                res += "     ";
            }

            if (help_.help_array[i].description != "") {
                if (has_long_name || has_short_name) {
                res += ",  ";
                }
                res += help_.help_array[i].description;
            } else {
                res += "     ";
            }

            if ((help_.help_array[i].long_name != "" && ref_arguments_[help_.help_array[i].long_name]->is_multivalue) ||
                (help_.help_array[i].short_name != "" && ref_arguments_[help_.help_array[i].short_name]->is_multivalue)) {
                res += " [repeated, min args = " + std::to_string(ref_arguments_[help_.help_array[i].long_name]->mincount) + "]";
            }
            if (help_.help_array[i].dft != "") {
                res += " [default = " + help_.help_array[i].dft + "]";
            }
            res += "\n";
        }

        res += "\n" + help_.last_string_help_desc;
        return res;
    }
    
    ArgParser& ArgParser::Default(const char *value) {
        help_.help_array.back().dft = value;
        StringArgument *temp = dynamic_cast<StringArgument*>(ref_arguments_[current_key_]);
        temp->is_initilized = true;
        *temp->str_ref = value;
        return *this;
    }

    ArgParser& ArgParser::Default(const int &value) {
        help_.help_array.back().dft = std::to_string(value);
        IntArgument *temp = dynamic_cast<IntArgument*>(ref_arguments_[current_key_]);
        temp->is_initilized = true;
        *temp->num_ref = value;
        return *this;
    }

    ArgParser& ArgParser::Default(const bool &value) {
        if (value) {
            help_.help_array.back().dft = "true";
        } else {
            help_.help_array.back().dft = "false";
        }
        FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[current_key_]);
        temp->is_initilized = true;
        *temp->flag_ref = value;
        return *this;
    }

    ArgParser& ArgParser::Positional() {
        positional_ = current_key_;
        return *this;
    }
}