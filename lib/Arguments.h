#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

 namespace ArgumentParser {

    enum class Type : uint8_t {
        kNone,
        kString,
        kInt,
        kFlag,
        kHelp
    };

    template<typename T>
    class ValueKeeper {
        public:
            std::vector<T> args_;
            std::vector<T>* args_pointer_ = &args_;
            T arg_;
            T* arg_pointer_ = &arg_;
            T default_value;
    };

    class Argument {
        public:            
            virtual ~Argument() = default;
            Argument(const char &short_name, const std::string &long_name, const std::string &description, const Type &type);
            Argument() = default;

            bool is_multivalue = false;
            size_t min_cnt = 0;

            Type ReturnType();

            bool is_initialized = false;

            char short_name = '\0';
            std::string long_name = "";
            std::string description = "";
            Type type = Type::kNone;
    };

    class StringArgument : public Argument {
        public:
            using Argument::Argument;
            ~StringArgument() = default;

            ValueKeeper<std::string> vlk;
    };

    class IntArgument : public Argument {
        public:
            using Argument::Argument;
            ~IntArgument() = default;

            ValueKeeper<int> vlk;
    };


    class FlagArgument : public Argument {
        public:
            using Argument::Argument;
            ~FlagArgument() = default;

            ValueKeeper<bool> vlk;
    };

    class HelpDescription {
        public:
            struct Node {
                char short_name = '\0';
                std::string long_name = "";
                std::string description = "";
                std::string default_value = "";
                Type type = Type::kNone;
            };

            void CreateNode(const char &short_name, const std::string &long_name, const std::string &description, Type type);
            std::string CreateDescription(bool &help_is_added, std::unordered_map<std::string, Argument*> &ref_arguments, const std::string& name);

            std::string first_string_help_descr = "";
            std::string last_string_help_descr = "";
            std::vector<Node> help_array;
    };

    class HelpArgument : public Argument {
        public:
            using Argument::Argument;
            ~HelpArgument() = default;
            void FillHelpFields(const char &shrt_name, const std::string &lng_name, const std::string &descr);

            HelpDescription help_descr;
            bool help_is_added = false;
    };

}; 