#include <sstream>
#include <fstream>

#include <gtest/gtest.h>
#include <lib/ArgParser.h>

using namespace ArgumentParser;

std::vector<std::string> SplitString(const std::string& str) {
    std::istringstream iss(str);

    return {std::istream_iterator<std::string>(iss), std::istream_iterator<std::string>()};
}


TEST(ArgParserTestSuite, EmptyTest) {
    ArgParser parser("My Empty Parser");

    ASSERT_TRUE(parser.Parse(SplitString("app")));
}


TEST(ArgParserTestSuite, StringTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument("param1");

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=value1")));
    ASSERT_EQ(parser.GetStringValue("param1"), "value1");
}


TEST(ArgParserTestSuite, WrongArgumentNameTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument("param1");

    ASSERT_FALSE(parser.Parse(SplitString("app --param=value1")));
}


TEST(ArgParserTestSuite, WrongArgumentNameAndCorrectArgumentTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument("param1");
    parser.AddStringArgument("param2");

    ASSERT_FALSE(parser.Parse(SplitString("app --param=value1 --param2=value2")));
    ASSERT_EQ(parser.GetStringValue("param2"), "value2");
}


TEST(ArgParserTestSuite, AllTypes) {
    ArgParser parser("My Parser");
    std::vector<int> values;
    parser.AddStringArgument("param1").Default("52");
    parser.AddIntArgument("param2").MultiValue(2).Positional().StoreValues(values);
    parser.AddFlag('p', "param3", "Some description").Default(false);
    parser.AddStringArgument("param4");
    parser.AddHelp("help");

    ASSERT_TRUE(parser.Parse(SplitString("app 666 52 45 --param1=value2 --param4 qwerty")));
    ASSERT_EQ(values[0], 666);
    ASSERT_EQ(values[2], 45);
    ASSERT_EQ(parser.GetStringValue("param4"), "qwerty");
    ASSERT_FALSE(parser.Help());
}


TEST(ArgParserTestSuite, PositionalButNotMulitvalue) {
    ArgParser parser("My Parser");
    std::vector<int> values;
    parser.AddStringArgument("param1").Default("string");
    parser.AddIntArgument("param2").Positional();

    ASSERT_TRUE(parser.Parse(SplitString("app 666")));
    ASSERT_EQ(parser.GetIntValue("param2"), 666);
    ASSERT_EQ(parser.GetStringValue("param1"), "string");
}


TEST(ArgParserTestSuite, PostionalMultivalueFlag) {
    ArgParser parser("My Parser");
    std::vector<int> values;
    parser.AddFlag("flag1").Positional().MultiValue();
    parser.AddIntArgument("param2");

    ASSERT_TRUE(parser.Parse(SplitString("app --param2 666 q w e r t y")));
    ASSERT_EQ(parser.GetFlag("flag1", 2), true);
    ASSERT_EQ(parser.GetIntValue("param2"), 666);
}


TEST(ArgParserTestSuite, WrongArgumentNameAndDefaultArgumentTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument("param1").Default("52");
    parser.AddStringArgument("param2");

    ASSERT_FALSE(parser.Parse(SplitString("app --param=value1 --param2=value2")));
    ASSERT_EQ(parser.GetStringValue("param2"), "value2");
    ASSERT_EQ(parser.GetStringValue("param1"), "52");
}


TEST(ArgParserTestSuite, StringPositional) {
    ArgParser parser("My Parser");
    std::vector<std::string> values;
    parser.AddStringArgument("param1").MultiValue().Positional().StoreValues(values);

    ASSERT_TRUE(parser.Parse(SplitString("app value4 --param1=value1 value2 value3")));
    ASSERT_EQ(values[0], "value4");
    ASSERT_EQ(values.size(), 4);
}


TEST(ArgParserTestSuite, ShortNameTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument('p', "param1");

    ASSERT_TRUE(parser.Parse(SplitString("app -p=value1")));
    ASSERT_EQ(parser.GetStringValue("param1"), "value1");
}


TEST(ArgParserTestSuite, DefaultTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument("param1").Default("value1");

    ASSERT_TRUE(parser.Parse(SplitString("app")));
    ASSERT_EQ(parser.GetStringValue("param1"), "value1");
}


TEST(ArgParserTestSuite, NoDefaultTest) {
    ArgParser parser("My Parser");
    parser.AddStringArgument("param1");

    ASSERT_FALSE(parser.Parse(SplitString("app")));
}


TEST(ArgParserTestSuite, StoreValueTest) {
    ArgParser parser("My Parser");
    std::string value;
    parser.AddStringArgument("param1").StoreValue(value);

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=value1")));
    ASSERT_EQ(value, "value1");
}


TEST(ArgParserTestSuite, MultiStringTest) {
    ArgParser parser("My Parser");
    std::string value;
    parser.AddStringArgument("param1").StoreValue(value);
    parser.AddStringArgument('a', "param2");

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=value1 --param2=value2")));
    ASSERT_EQ(parser.GetStringValue("param2"), "value2");
}


TEST(ArgParserTestSuite, FlagsTest) {
    ArgParser parser("My Parser");
    std::vector<bool> values;
    parser.AddFlag('p', "param1").MultiValue().StoreValues(values);

    ASSERT_TRUE(parser.Parse(SplitString("app -p --param1 -p")));
    ASSERT_EQ(values[0], true);
    ASSERT_EQ(values[1], true);
    ASSERT_EQ(values[2], true);
    ASSERT_EQ(values.size(), 3);
}


TEST(ArgParserTestSuite, MixedNamedAndMultiValueArgumentsTest) {
    ArgParser parser("My Parser");
    std::string param1;
    std::vector<std::string> param2;
    std::vector<std::string> params;
    parser.AddStringArgument("param1").StoreValue(param1);
    parser.AddStringArgument("param2").MultiValue().StoreValues(param2);
    parser.AddStringArgument("params").MultiValue().Positional().StoreValues(params);

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=report.txt --param2=read write execute")));
    ASSERT_EQ(param1, "report.txt");
    ASSERT_EQ(param2.size(), 1);
    ASSERT_EQ(params[0], "write");
    ASSERT_EQ(params[1], "execute");
}


TEST(ArgParserTestSuite, IntTest) {
    ArgParser parser("My Parser");
    parser.AddIntArgument("param1");

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=100500")));
    ASSERT_EQ(parser.GetIntValue("param1"), 100500);
}


TEST(ArgParserTestSuite, MultiValueTest) {
    ArgParser parser("My Parser");
    std::vector<int> int_values;
    parser.AddIntArgument('p', "param1").MultiValue().StoreValues(int_values);

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=1 --param1=2 --param1=3")));
    ASSERT_EQ(parser.GetIntValue("param1", 0), 1);
    ASSERT_EQ(int_values[1], 2);
    ASSERT_EQ(int_values[2], 3);
}


TEST(ArgParserTestSuite, OnlyMultiValue) {
    ArgParser parser("My Parser");
    std::vector<int> int_values;
    parser.AddIntArgument('p', "param1").MultiValue(4);

    ASSERT_FALSE(parser.Parse(SplitString("app --param1=1 --param1=2 --param1=3")));
}


TEST(ArgParserTestSuite, MinCountMultiValueTest) {
    ArgParser parser("My Parser");
    std::vector<int> int_values;
    size_t MinArgsCount = 10;
    parser.AddIntArgument('p', "param1").MultiValue(MinArgsCount).StoreValues(int_values);

    ASSERT_FALSE(parser.Parse(SplitString("app --param1=1 --param1=2 --param1=3")));
}


TEST(ArgParserTestSuite, MinCountMultiValueAndDefaultTest) {
    ArgParser parser("My Parser");
    std::vector<int> int_values;
    size_t MinArgsCount = 3;
    parser.AddIntArgument('p', "param1").MultiValue(MinArgsCount).StoreValues(int_values);
    parser.AddStringArgument("param2").Default("52");

    ASSERT_TRUE(parser.Parse(SplitString("app --param1=1 --param1=2 --param1=3")));
    ASSERT_EQ(int_values[0], 1);
    ASSERT_EQ(int_values[2], 3);
    ASSERT_EQ(parser.GetStringValue("param2"), "52");
}


TEST(ArgParserTestSuite, FlagTest) {
    ArgParser parser("My Parser");
    parser.AddFlag('f', "flag1");

    ASSERT_TRUE(parser.Parse(SplitString("app --flag1")));
    ASSERT_TRUE(parser.GetFlag("flag1"));
}


TEST(ArgParserTestSuite, MultiFlagTest) {
    ArgParser parser("My Parser");
    bool flag3;
    parser.AddFlag('a', "flag1");
    parser.AddFlag('b', "flag2").Default(true);
    parser.AddFlag('c', "flag3").StoreValue(flag3);

    ASSERT_TRUE(parser.Parse(SplitString("app -ac")));
    ASSERT_TRUE(parser.GetFlag("flag1"));
    ASSERT_TRUE(parser.GetFlag("flag2"));
    ASSERT_TRUE(flag3);
}


TEST(ArgParserTestSuite, CombinedFlagsTest) {
    ArgParser parser("My Parser");
    bool flag3;
    parser.AddFlag('a', "flag1");
    parser.AddFlag('b', "flag2").Default(true);
    parser.AddFlag('c', "flag3").StoreValue(flag3);
    parser.AddFlag('e', "flag4").Default(false);

    ASSERT_TRUE(parser.Parse(SplitString("app -acb")));
    ASSERT_TRUE(parser.GetFlag("flag1"));
    ASSERT_TRUE(parser.GetFlag("flag2"));
    ASSERT_TRUE(parser.GetFlag("b"));
    ASSERT_FALSE(parser.GetFlag("e"));
    ASSERT_TRUE(flag3);
}


TEST(ArgParserTestSuite, PositionalArgTest) {
    ArgParser parser("My Parser");
    std::vector<int> values;
    parser.AddIntArgument("Param1").MultiValue(1).Positional().StoreValues(values);

    ASSERT_TRUE(parser.Parse(SplitString("app 1 2 3 4 5")));
    ASSERT_EQ(values[0], 1);
    ASSERT_EQ(values[2], 3);
    ASSERT_EQ(values.size(), 5);
}


TEST(ArgParserTestSuite, PositionalAndNormalArgTest) {
    ArgParser parser("My Parser");
    std::vector<int> values;
    parser.AddFlag('f', "flag", "Flag");
    parser.AddIntArgument('n', "number", "Some Number");
    parser.AddIntArgument("Param1").MultiValue(1).Positional().StoreValues(values);

    ASSERT_TRUE(parser.Parse(SplitString("app -n 0 1 2 3 4 5 -f")));
    ASSERT_TRUE(parser.GetFlag("flag"));
    ASSERT_EQ(parser.GetIntValue("number"), 0);
    ASSERT_EQ(values[0], 1);
    ASSERT_EQ(values[2], 3);
    ASSERT_EQ(values.size(), 5);
}


TEST(ArgParserTestSuite, RepeatedParsingTest) {
    ArgParser parser("My Parser");
    parser.AddHelp('h', "help", "Some Description about program");
    parser.AddStringArgument('i', "input", "File path for input file");
    parser.AddStringArgument('o', "output", "File path for output directory");
    parser.AddFlag('s', "flag1", "Read first number");
    parser.AddFlag('p', "flag2", "Read second number");
    parser.AddIntArgument("number", "Some Number");

    ASSERT_TRUE(parser.Parse(SplitString("app --number 2 -s -i test -o=test")));

    if (parser.GetFlag("flag1")) {
      parser.AddIntArgument("first", "First Number");
    } else if (parser.GetFlag("flag2")) {
      parser.AddIntArgument("second", "Second Number");
    }

    ASSERT_TRUE(parser.Parse(SplitString("app --number 2 -s -i test -o=test --first=52")));
    ASSERT_EQ(parser.GetIntValue("first"), 52);
}


TEST(ArgParserTestSuite, HelpTest) {
    ArgParser parser("My Parser");
    parser.AddHelp('h', "help", "Some Description about program");

    ASSERT_TRUE(parser.Parse(SplitString("app --help")));
    ASSERT_TRUE(parser.Help());
}


TEST(ArgParserTestSuite, SimplyAddHelpTest) {
    ArgParser parser("My Parser");
    parser.AddHelp('h', "help");
    parser.AddIntArgument('n', "number");

    ASSERT_FALSE(parser.Parse(SplitString("app")));
    ASSERT_FALSE(parser.Help());
}


TEST(ArgParserTestSuite, HelpStringTest) {
    ArgParser parser("My Parser");
    parser.AddHelp('h', "help", "Some Description about program");
    parser.AddStringArgument('i', "input", "File path for input file").MultiValue(1);
    parser.AddFlag('s', "flag1", "Use some logic").Default(true);
    parser.AddFlag('p', "flag2", "Use some logic");
    parser.AddIntArgument("number", "Some Number");


    ASSERT_TRUE(parser.Parse(SplitString("app --help")));
    // ASSERT_EQ(
    //     parser.HelpDescription(),
    //     "My Parser\n"
    //     "Some Description about program\n"
    //     "\n"
    //     "-i,  --input=<string>,  File path for input file [repeated, min args = 1]\n"
    //     "-s,  --flag1,  Use some logic [default = true]\n"
    //     "-p,  --flag2,  Use some logic\n"
    //     "     --number=<int>,  Some Number\n"
    //     "\n"
    //     "-h, --help Display this help and exit\n"
    // );
}


TEST(ArgParserTestSuite, HelpDescriptionWithoutHelpAddedTest) {
    ArgParser parser("My Parser");

    ASSERT_EQ(parser.HelpDescription(), "My Parser\n");
}


TEST(ArgParserTestSuite, HelpDescriptionWothShortName) {
    ArgParser parser("My Parser");
    parser.AddHelp('h', "help", "Some Description about program");
    parser.AddFlag('p', "flag1");
    ASSERT_TRUE(parser.Parse(SplitString("app --help")));
//     ASSERT_EQ(
//         parser.HelpDescription(),
//         "My Parser\n"
//         "Some Description about program\n"
//         "\n"
//         "-p, flag1\n"
//         "\n"
//         "-h, --help Display this help and exit"
//     );
}
