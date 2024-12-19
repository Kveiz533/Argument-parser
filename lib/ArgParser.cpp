#include "ArgParser.h"


namespace ArgumentParser {

    ArgParser::ArgParser(std::string name)
        : name_(name) {
    }

    ArgParser::~ArgParser() {
        for (int i = 0; i < help_.help_descr.help_array.size(); i++) {
            delete ref_arguments_[help_.help_descr.help_array[i].long_name];
        }
    }

    void ArgParser::AddArgument(std::string key, std::string value) {
        Type type = Type::kNone;
        if (ref_arguments_.find(key) != ref_arguments_.end()) {
            type = ref_arguments_[key]->ReturnType();
        }
        if (help_.short_name == key[0] || help_.long_name == key) {
            type = Type::kHelp;
        }
        switch (type) {
            case Type::kString:
                AddParseArgument<StringArgument, std::string>(value, key);
                return;
            case Type::kInt:
                AddParseArgument<IntArgument, int>(std::stoi(value), key);
                return;
            case Type::kFlag:
                AddParseArgument<FlagArgument, bool>(true, key);
                return;
            case Type::kHelp:
                help_.is_initialized = true;
                return;
            default:
                have_wrong_argument_ = true;
                return;
        }
    }

    bool ArgParser::CombinedFlags(std::string &key, int &pos) {
        if (pos != 1) {
            return false;
        }
        for (int i = 0; i < key.size(); i++) {
            std::string cur_letter (1, key[i]);
            if (ref_arguments_.find(cur_letter) != ref_arguments_.end() &&
                ref_arguments_[cur_letter]->ReturnType() == Type::kFlag) {
                FlagArgument *temp = dynamic_cast<FlagArgument*>(ref_arguments_[cur_letter]);
                if (temp->is_multivalue) {
                    temp->vlk.args_pointer_->push_back(true);
                } else {
                    *temp->vlk.arg_pointer_ = true;
                }
                return true;
            }
        }
        return false;
    }

    int ArgParser::FindDash(std::string& arg) {
        if (arg[1] == '-') {
            return 2;
        } else if (arg[0] == '-') {
            return 1;
        }
        return 0;
    }

    std::string ArgParser::FindValue(std::string &arg, std::string &key, int &i, std::vector <std::string> &array) {
        if (ref_arguments_.find(key) !=  ref_arguments_.end() && ref_arguments_[key]->ReturnType() != Type::kFlag
            && help_.long_name != key && help_.short_name != key[0]) {
            if (arg.find('=') < arg.size()) {
                return arg.substr(arg.find('=') + 1, arg.size());
            } else {
                ++i;
                return array[i];
            }
        }
        return arg;
    }

    bool ArgParser::Parse(std::vector <std::string> array) {
        for (int i = 1; i < array.size(); i++) {
            std::string arg = array[i];
            std::string value = arg;
            std::string key = positional_;
            int pos = FindDash(arg);

            if (pos && (arg[1] < '0' || arg[1] > '9')) {
                key = arg.substr(pos, std::min(arg.find('=') - pos, arg.size()));

                if (CombinedFlags(key, pos)) {
                    continue;
                }
                value = FindValue(arg, key, i, array);
            }
            AddArgument(key, value);
        }

        return (MinCountMultiValue() || help_.is_initialized) && !have_wrong_argument_;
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
            if (!elem.second->is_initialized) {
                return false;
            }
            if (elem.second->is_multivalue) {
                Type type = elem.second->ReturnType();
                switch (type) {
                    case Type::kString:
                        if (!CheckArgNumber<StringArgument>(elem.second)) {
                            return false;
                        }
                        break;
                    case Type::kInt:
                        if (!CheckArgNumber<IntArgument>(elem.second)) {
                            return false;
                        }
                        break;
                    case Type::kFlag: 
                        if (!CheckArgNumber<FlagArgument>(elem.second)) {
                            return false;
                        }
                        break;
                    default:
                        break;
                }
            }
        }
        return true;
    }
    
    ArgParser& ArgParser::AddStringArgument(const char &short_name, const std::string &long_name, const std::string &description) {
        return AddArgument<StringArgument>(short_name, long_name, description, Type::kString);
    }
        
    ArgParser& ArgParser::AddStringArgument(const std::string &long_name, const std::string &description) {
        return AddStringArgument(kNullShortName_, long_name, description);
    }

    ArgParser& ArgParser::AddIntArgument(const char &short_name, const std::string &long_name, const std::string &description) {
        return AddArgument<IntArgument>(short_name, long_name, description, Type::kInt);
    }
        
    ArgParser& ArgParser::AddIntArgument(const std::string &long_name, const std::string &description) {
        return AddIntArgument(kNullShortName_, long_name, description);
    }

    ArgParser& ArgParser::AddFlag(const char &short_name, const std::string &long_name, const std::string &description) {
        return AddArgument<FlagArgument>(short_name, long_name, description, Type::kFlag);
    }

    ArgParser& ArgParser::AddFlag(const std::string &long_name, const std::string &description) {
        return AddFlag(kNullShortName_, long_name, description);
    }
        
    ArgParser& ArgParser::AddHelp(const char &short_name, const std::string &long_name, const std::string &description) {
        help_.FillHelpFields(short_name, long_name, description);
        return *this;
    }

    ArgParser& ArgParser::AddHelp(const std::string &long_name, const std::string &description) {
        return AddHelp(kNullShortName_, long_name, description);
    }

    ArgParser& ArgParser::MultiValue(size_t min_args_count) {
        ref_arguments_[current_key_]->is_multivalue = true;
        ref_arguments_[current_key_]->min_cnt = min_args_count;
        return *this;
    }

    ArgParser& ArgParser::StoreValue(std::string &value) {
        return SetStoreValue<StringArgument, std::string>(value);
    }

    ArgParser& ArgParser::StoreValue(int &value) {
        return SetStoreValue<IntArgument, int>(value);
    }

    ArgParser& ArgParser::StoreValue(bool &value) {
        return SetStoreValue<FlagArgument, bool>(value);
    }

    ArgParser& ArgParser::StoreValues(std::vector<std::string> &value) {
        return SetStoreValues<StringArgument, std::string>(value);
    }

    ArgParser& ArgParser::StoreValues(std::vector<int> &value) {
        return SetStoreValues<IntArgument, int>(value);
    }

    ArgParser& ArgParser::StoreValues(std::vector<bool> &value) {
        return SetStoreValues<FlagArgument, bool>(value);
    }

    std::string ArgParser::GetStringValue(const std::string value, const int ind) {
        return GetValue<StringArgument, std::string>(value, ind);
    }

    int ArgParser::GetIntValue(const std::string value, const int ind) {
        return GetValue<IntArgument, int>(value, ind);
    }
        
    bool ArgParser::GetFlag(const std::string value, const int ind) {
        return GetValue<FlagArgument, bool>(value, ind);
    }
        
    bool ArgParser::Help() {
        return help_.is_initialized;
    }
    
    std::string ArgParser::HelpDescription() {
        return help_.help_descr.CreateDescription(help_.help_is_added, ref_arguments_, name_);
    }
    
    ArgParser& ArgParser::Default(const char *value) {
        help_.help_descr.help_array.back().default_value = value;
        return SetDefault<StringArgument, std::string>(value);
    }

    ArgParser& ArgParser::Default(const int &value) {
        help_.help_descr.help_array.back().default_value = std::to_string(value);
        return SetDefault<IntArgument, int>(value);
    }

    ArgParser& ArgParser::Default(const bool &value) {
        if (!value) {
            help_.help_descr.help_array.back().default_value = "fasle";
        } else {
            help_.help_descr.help_array.back().default_value = "true";
        }
        return SetDefault<FlagArgument, bool>(value);
    }

    ArgParser& ArgParser::Positional() {
        positional_ = current_key_;
        return *this;
    }
}