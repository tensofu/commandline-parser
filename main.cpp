#include <iostream>
#include <typeinfo>

#include "utils/argconfig.h"
#include "utils/argparser.h"
#include "utils/timer.h"

int main(int argc, char **argv) {
  // Timer to see how long the program runs.
  Timer::Timer timer {};
  
  // Start constructing the ArgParser
  ArgParser myParser("program description");
  myParser.add_argument({"-a", "--arg1"}, ArgConfig().help("this is first arg").required(true));
  myParser.add_argument({"-b", "--arg2"},
                        ArgConfig().help("this is second arg").default_val("b"));            // optional, defaults to b
  myParser.add_argument({"-c", "--arg3"}, ArgConfig().help("this is third arg").narg('+'));  // accepts 1 or more args
  myParser.add_argument({"-d", "--arg4"}, ArgConfig().help("this is fourth arg").narg('?')); // accepts 0 or more args
  myParser.add_argument({"-e", "--arg5"},
                        ArgConfig().help("this is fifth arg").narg(5).required(true));       // accepts exactly 5 args
  myParser.parse(argc, argv);

  // print for debug
  printf("\nProgram Description: %s \n", myParser.description().c_str());
  for (const auto &cfg : myParser.arg_cfgs) {
    printf("opts: ");
    for (const auto &opt : cfg.get_opts())
      printf("%s ", opt.c_str());
    const char q = cfg.get_quantifier();
    printf("| quantifier: %c", q ? q : '_');
    const std::string def_val = cfg.get_default_val();
    printf(" | nargs: %d | default value: %s | ", cfg.get_nargs(), !def_val.empty() ? def_val.c_str() : "_");
    printf("req: %d | help: %s \n", cfg.get_required(), cfg.get_help().c_str());
  }
  printf("\n");

  const int arg1              = myParser.get<int>("arg1");
  const std::string arg2      = *myParser.get_maybe<std::string>("arg2");
  const std::vector<int> arg3 = myParser.get_many<int>("arg3");
  const std::vector<int> arg4 = *myParser.get_many_maybe<int>("arg4");
  const std::vector<int> arg5 = *myParser.get_many_maybe<int>("arg5");

  // printing
  // Print out the values and their type
  std::cout << "arg1: " << arg1 << " | " << typeid(arg1).name() << std::endl;
  std::cout << "arg2: " << arg2 << " | " << typeid(arg2).name() << std::endl;

  // vector arg3
  std::cout << "arg3: ";
  for (const auto &i : arg3) {
    std::cout << i << " ";
  }
  std::cout << "| " << typeid(arg3).name() << std::endl;

  // vector arg4
  std::cout << "arg4: ";
  for (const auto &i : arg4) {
    std::cout << i << " ";
  }
  std::cout << "| " << typeid(arg4).name() << std::endl;

  // vector arg5
  std::cout << "arg5: ";
  for (const auto &i : arg5) {
    std::cout << i << " ";
  }
  std::cout << "| " << typeid(arg5).name() << std::endl;

  const double elapsed_time = timer.elapsed();
  std::cout << "Elapsed time: " << elapsed_time << "s" << std::endl;

  return 0;
}
