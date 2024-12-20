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

        bool CombinedFlags(std::string &key, int &pos);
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

        int FindDash(std::string& arg);
        std::string FindValue(std::string &arg, std::string &key, int &i, std::vector<std::string> &array);

        template <class T>
        bool CheckArgNumber(Argument* elem) {
            T *temp = dynamic_cast<T*>(elem); 
            if ((*temp->vlk.args_pointer_).size() < temp->min_cnt) {
                return false;
            }
            return true;
        }

        template <class T, class U>
        ArgParser& SetDefault(const U &value) {
            T *temp = dynamic_cast<T*>(ref_arguments_[current_key_]);
            temp->is_initialized = true;
            *temp->vlk.arg_pointer_ = value;
            return *this;
        }

        template <class T, class U>
        ArgParser& SetStoreValue(U &value) {
            T *temp = dynamic_cast<T*>(ref_arguments_[current_key_]);
            temp->vlk.arg_pointer_ = &value;
            return *this;
        }

        template <class T, class U>
        ArgParser& SetStoreValues(std::vector<U> &value) {
            T *temp = dynamic_cast<T*>(ref_arguments_[current_key_]);
            temp->vlk.args_pointer_ = &value;
            return *this;
        }


        template <class T, class U>
        U GetValue(const std::string value, const int ind) {
            T *temp = dynamic_cast<T*>(ref_arguments_[value]);
            if (ind == kSearchNotInVector_) {
                return *temp->vlk.arg_pointer_;
            }
            return (*temp->vlk.args_pointer_)[ind];
        }

        template <class T, class U>
        void AddParseArgument(U value, std::string key) {
            T *temp = dynamic_cast<T*>(ref_arguments_[key]);
            temp->is_initialized = true;
            if (temp->is_multivalue) {
                (*temp->vlk.args_pointer_).push_back(value);
            } else {
                *temp->vlk.arg_pointer_ = value;
            }
        }

        template <class T>
        ArgParser& AddArgument(const char short_name, const std::string long_name, const std::string description, Type type) {
            T* new_arg = new T(short_name, long_name, description, type);
            ref_arguments_[long_name] = new_arg;
            
            if (short_name) {
                std::string temp(1, short_name);
                ref_arguments_[temp] = new_arg;
            }
            if (std::is_same<T, FlagArgument>::value) {
                new_arg->is_initialized = true;
            }
            current_key_ = long_name;
            help_.help_descr.CreateNode(short_name, long_name, description, type);
            return *this;
        }

    private:
        std::string name_ = "";

        const char kNullShortName_ = '\0';
        const int kSearchNotInVector_ = -1;
        const bool kIsMultiStoreValue = true;

        std::string current_key_ = "";
        std::string positional_ = "";

        std::unordered_map<std::string, Argument*> ref_arguments_;

        HelpArgument help_;
        bool have_wrong_argument_ = false;
    };
};