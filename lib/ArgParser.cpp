#include "ArgParser.h"


namespace ArgumentParser {

    ArgParser::ArgParser(std::string name)
        : name_(name) {
    }

    ArgParser::~ArgParser() {
        for (int i = 0; i < help_array_.size(); i++) {
            if (help_array_[i].type == "=<string>") {
                delete ref_val_string_[help_array_[i].long_name];
            } else if (help_array_[i].type == "=<int>") {
                delete ref_val_int_[help_array_[i].long_name];
            } else {
                delete ref_val_bool_[help_array_[i].long_name];
            }
        }
    }

    std::vector<bool> ArgParser::CheckType(std::string &key) {
        std::vector<bool> res = {false, false, false, false};
        if (ref_val_string_.find(key) != ref_val_string_.end()) {
            res[0] = true;
        } else if (ref_val_int_.find(key) != ref_val_int_.end()) {
            res[1] = true;
        } else if (ref_val_bool_.find(key) != ref_val_bool_.end()) {
            res[2] = true;
        }  else {
            res[3] = true;   
        }
        return res;
    }

    bool ArgParser::IsMulti(std::string key) {
        return multi_value_.find(key) != multi_value_.end();
    }

    bool ArgParser::CombinedFlags(std::string key) {
        bool done = false;
        for (int i = 0; i < key.size(); i++) {
            std::string cur_letter (1, key[i]);
            if (ref_val_bool_.find(cur_letter) != ref_val_bool_.end()) {
                ref_val_bool_[cur_letter]->is_initilized = true;
                bool is_multi = IsMulti(cur_letter);
                done = true;
                if (is_multi) {
                    ref_val_bool_[cur_letter]->flag_lst_ref->push_back(true);
                } else {
                    *ref_val_bool_[cur_letter]->flag_ref = true;
                }
            }
        }

        return done;
    }

    bool ArgParser::Parse(std::vector <std::string> array) {
        std::string arg = "";
        std::string key = "";
        std::string value = "";
        for (int i = 1; i < array.size(); i++) {
            value = "";
            arg = array[i];
            key = positional_;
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

                if (ref_val_bool_.find(key) == ref_val_bool_.end() && std::find(ref_val_help_.begin(), ref_val_help_.end(), key) == ref_val_help_.end()) {
                    if (std::find(arg.begin(), arg.end(), '=') != arg.end()) {
                        value = arg.substr(arg.find('=') + 1, arg.size());
                    } else {
                        value = array[i + 1];
                        ++i;
                    }
                }
            }
            
            if (value == "") {
                value = arg;
            }

            std::vector<bool> flags = CheckType(key);
            bool is_multi = IsMulti(key);
            bool is_str = flags[0];
            bool is_num = flags[1];
            bool is_flag = flags[2];
            bool is_help = flags[3];
                
            if (is_str) {
                ref_val_string_[key]->is_initilized = true;
                if (is_multi) {
                    ref_val_string_[key]->str_lst_ref->push_back(value);
                } else {
                    *ref_val_string_[key]->str_ref = value;
                }
            } else if (is_num) {
                ref_val_int_[key]->is_initilized = true;
                    if (is_multi) {
                    ref_val_int_[key]->num_lst_ref->push_back(std::stoi(value));
                } else {
                    *ref_val_int_[key]->num_ref = std::stoi(value);
                }
            } else if (is_flag) {
                ref_val_bool_[key]->is_initilized = true;
                if (is_multi) {
                    ref_val_bool_[key]->flag_lst_ref->push_back(true);
                } else {
                    *ref_val_bool_[key]->flag_ref = true;
                }
            } else {
                help_is_initialized_ = true;
            }

        }
        return (ArgParser::MinCountMultiValue() || help_is_initialized_);
    }

    bool ArgParser::Parse(int argc, char **argv) {
        std::vector<std::string> arguments;
        for (int i = 0; i < argc; i++) {
            arguments.push_back(argv[i]);
        }
        return Parse(arguments);
    }

    bool ArgParser::MinCountMultiValue() {
        size_t min_count = 0;

        for (auto elem: ref_val_string_) {
            if (!elem.second->is_initilized) {
                return false;
            }
            if (multi_value_.find(elem.first) != multi_value_.end()) {
                min_count = multi_value_[elem.first];
                return (*elem.second->str_lst_ref).size() >= min_count;
            }
        }

        for (auto elem: ref_val_int_) {
            if (!elem.second->is_initilized) {
                return false;
            }
            if (multi_value_.find(elem.first) != multi_value_.end()) {
                min_count = multi_value_[elem.first];
                return (*elem.second->num_lst_ref).size() >= min_count;
            }
        }
        
        for (auto elem: ref_val_bool_) {
            if (!elem.second->is_initilized) {
                return false;
            }
            if (multi_value_.find(elem.first) != multi_value_.end()) {
                min_count = multi_value_[elem.first];
                return (*elem.second->flag_lst_ref).size() >= min_count;
            }
        }

        return true;
    }

    ArgParser& ArgParser::AddStringArgument(const char &short_name, const std::string &long_name, const std::string &description) {
        current_key_.clear();
        Node_string* new_node = new Node_string;
        std::string cur_str(1, short_name);
        if (short_name != '\0') {
            ref_val_string_[cur_str] = new_node;
            current_key_.push_back(cur_str);
        } else {
            cur_str = "";
        }
        if (long_name != "") {
            ref_val_string_[long_name] = new_node;
            current_key_.push_back(long_name);
        } 
        if (description != "") {
            ref_val_string_[description] = new_node;
            current_key_.push_back(description);
        }
        MakeHelp(cur_str, long_name, description, "=<string>");
        return *this;
    }
        
    ArgParser& ArgParser::AddStringArgument(const std::string &long_name, const std::string &description) {
        return AddStringArgument(KNullShorName_, long_name, description);
    }

    ArgParser& ArgParser::AddIntArgument(const char &short_name, const std::string &long_name, const std::string &description) {
        current_key_.clear();
        Node_int* new_node = new Node_int;
        std::string cur_str(1, short_name);
        if (short_name != '\0') {
            ref_val_int_[cur_str] = new_node;
            current_key_.push_back(cur_str);
        } else {
            cur_str = "";
        }
        if (long_name != "") {
            ref_val_int_[long_name] = new_node;
            current_key_.push_back(long_name);
        } 
        if (description != "") {
            ref_val_int_[description] = new_node;
            current_key_.push_back(description);
        }
        MakeHelp(cur_str, long_name, description, "=<int>");
        return *this;
    }
        
    ArgParser& ArgParser::AddIntArgument(const std::string &long_name, const std::string &description) {
        return AddIntArgument(KNullShorName_, long_name, description);
    }

    ArgParser& ArgParser::AddFlag(const char &short_name, const std::string &long_name, const std::string &description) {
        current_key_.clear();
        Node_bool* new_node = new Node_bool;
        std::string line;
        std::string cur_str(1, short_name);
        if (short_name != '\0') {
            ref_val_bool_[cur_str] = new_node;
            line += '-' + cur_str;
            current_key_.push_back(cur_str);
        } else {
            cur_str = "";
        }
        if (long_name != "") {
            ref_val_bool_[long_name] = new_node;
            line += "--" + long_name;
            current_key_.push_back(long_name);
        } 
        if (description != "") {
            ref_val_bool_[description] = new_node;
            line += description;
            current_key_.push_back(description);
        }
        MakeHelp(cur_str, long_name, description, "");
        return *this;
    }

    ArgParser& ArgParser::AddFlag(const std::string &long_name, const std::string &description) {
        return AddFlag(KNullShorName_, long_name, description);
    }
   
    void ArgParser::MakeHelp(const std::string &short_name, const std::string &long_name, const std::string &description, std::string type) {
        Node newNode;
        newNode.short_name = short_name;
        newNode.long_name = long_name;
        newNode.description = description;
        newNode.type = type;
        help_array_.push_back(newNode);
    }
        
    ArgParser& ArgParser::AddHelp(const char &short_name, const std::string &long_name, const std::string &description) {
        if (short_name != '\0') {
            std::string cur_str(1, short_name);
            ref_val_help_.push_back(cur_str);
        }
        if (long_name != "") {
            ref_val_help_.push_back(long_name);
        } 
        if (description != "") {
            ref_val_help_.push_back(description);
        }
        help_is_added_ = true;
        return *this;
    }

    ArgParser& ArgParser::AddHelp(const std::string &long_name, const std::string &description) {
        return AddHelp(KNullShorName_, long_name, description);
    }

    ArgParser& ArgParser::MultiValue(size_t min_args_count) {
        for (auto elem: current_key_) {
            multi_value_[elem] = min_args_count;
        }
        return *this;
    }

    ArgParser& ArgParser::StoreValue(std::string &value) {
        ref_val_string_[current_key_[0]]->str_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValue(int &value) {
        ref_val_int_[current_key_[0]]->num_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValue(bool &value) {
        ref_val_bool_[current_key_[0]]->flag_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValues(std::vector<std::string> &value) {
        ref_val_string_[current_key_[0]]->str_lst_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValues(std::vector<int> &value) {
        ref_val_int_[current_key_[0]]->num_lst_ref = &value;
        return *this;
    }

    ArgParser& ArgParser::StoreValues(std::vector<bool> &value) {
        ref_val_bool_[current_key_[0]]->flag_lst_ref = &value;
        return *this;
    }

    std::string ArgParser::GetStringValue(const std::string value, const int ind) {
        if (ind == KSearchNotInVector_) {
            return *ref_val_string_[value]->str_ref;
        }
        return (*(ref_val_string_[value]->str_lst_ref))[ind];
    }

    std::string ArgParser::HelpDescription() {
        std::string res = name_ + "\n";

        if (!help_is_added_) {
            return res;
        }
        
        bool has_description = false;
        if (ref_val_help_.size() == 3 || (ref_val_help_.size() == 2 && ref_val_help_[0].size() != 1)) {
            has_description = true;
            res += ref_val_help_[ref_val_help_.size() - 1] + "\n" + "\n";
        }

        for (int i = 0; i < help_array_.size(); ++i) {
            if (help_array_[i].short_name != "") {
                res += "-" + help_array_[i].short_name + ",  ";
            } else {
                res += "    ";
            }
            res += "--" + help_array_[i].long_name + help_array_[i].type + ",  " + help_array_[i].description;
            if (IsMulti(help_array_[i].long_name)) {
                res += " [repeated, min args = " + std::to_string(multi_value_[help_array_[i].long_name]) + "]";
            }
            if (help_array_[i].dft != "") {
                res += " [default = " + help_array_[i].dft + "]";
            }
            res += "\n";
        }

        res += "\n";

        if (ref_val_help_.size() == 3) {
            res += '-' + ref_val_help_[0] + ", --" + ref_val_help_[1];
        } else if (ref_val_help_.size() == 1) {
            res += '-' + ref_val_help_[0];
        } else {
            if (has_description) {
                res += "--" + ref_val_help_[0];
            } else {
                res += '-' + ref_val_help_[0] + ", --" + ref_val_help_[1];
            }
        }

        res += " Display this help and exit\n";
        return res;
    }

    int ArgParser::GetIntValue(const std::string value, const int ind) {
        if (ind == KSearchNotInVector_) {
            return *ref_val_int_[value]->num_ref;
        }
        return (*(ref_val_int_[value]->num_lst_ref))[ind];
    }
        
    bool ArgParser::GetFlag(const std::string value, const int ind) {
        if (ind == KSearchNotInVector_) {
            return *ref_val_bool_[value]->flag_ref;
        }
        return (*(ref_val_bool_[value]->flag_lst_ref))[ind];
    }
        
    bool ArgParser::Help() {
        return help_is_added_;
    }

    ArgParser& ArgParser::Default(const char *value) {
        help_array_.back().dft = value;
        ref_val_string_[current_key_[0]]->is_initilized = true;
        *ref_val_string_[current_key_[0]]->str_ref = value;
        return *this;
    }

    ArgParser& ArgParser::Default(const int &value) {
        help_array_.back().dft = std::to_string(value);
        ref_val_int_[current_key_[0]]->is_initilized = true;
        *ref_val_int_[current_key_[0]]->num_ref = value;
        return *this;
    }

    ArgParser& ArgParser::Default(const bool &value) {
        if (value) {
            help_array_.back().dft = "true";
        } else {
            help_array_.back().dft = "false";
        }
        ref_val_bool_[current_key_[0]]->is_initilized = true;
        *ref_val_bool_[current_key_[0]]->flag_ref = value;
        return *this;
    }

    ArgParser& ArgParser::Positional() {
        positional_ = current_key_[0];
        return *this;
    }
}