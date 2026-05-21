/** @file compose.cpp
 *  @author Alexander Smirnov
 *
 *  This file is a part of the FIRE package
 *  Combines two tables files into one
 */
#include <chrono>
#include <flint/fmpz_mpoly.h>
#include <flint/nmod_mpoly.h>
#include <getopt.h>
#include <iostream>
#include <limits.h>
#include <omp.h>
#include <sstream>
#include <unistd.h>

#include "primes.h"
#include "tables.h"
#include "tools.h"

/**
 * Prime number we use for modular arithmetic.
 */
uint64_t prime = 0;
/**
 * Index of prime number in primes array in primes.cpp.
 */
unsigned short prime_number;

/**
 * Prints help on program usage
 * @param longOptions The struct containing options of the program
 */
void show_help(const option *longOptions) {
    std::cout << "Usage: compose [options] tables_1 tables_2 tables_output. "
                 "Combines two tables files into one. In case the expressions are repeated "
                 "the first file has the priority\n";

    std::map<std::string, std::string> expl;
    expl.emplace("help", "Show this help.");
    expl.emplace("verbose", "print more information");

    for (auto current_option = longOptions; current_option->name != nullptr; ++current_option) {
        auto expl_itr = expl.find(current_option->name);
        std::string value;
        if (expl_itr != expl.end()) {
            value = expl_itr->second;
        } else {
            value = "NO EXPLANATION YET!";
        }
        printf("\t");
        size_t spaces = 0;
        if (current_option->val > 32) {
            printf("-%c", static_cast<char>(current_option->val));
            spaces += 2;
            if (current_option->has_arg == required_argument) {
                printf(" <value>");
                spaces += 8;
            }
            printf(", ");
            spaces += 2;
        }
        printf("--%s", current_option->name);
        spaces += 2;
        spaces += strlen(current_option->name);
        if (current_option->has_arg == required_argument) {
            printf(" <value>");
            spaces += 8;
        }
        while (spaces < 27) {
            printf(" ");
            ++spaces;
        }
        printf("\t");
        std::string info{value};
        info = replace_all(info, "\n", "\n\t");
        while (spaces) {
            info = replace_all(info, "\n", "\n ");
            --spaces;
        }
        info = replace_all(info, "\n", "\n\t");
        std::cout << info << std::endl;
    }
}

/**
 * Entry Point for compose.cpp.
 * @param argc number of arguments
 * @param argv array of arguments
 * @return successfullness
 */
int main(int argc, char *argv[]) {

    option longOptions[] = {{"verbose", no_argument, nullptr, 'V'}, {nullptr, 0, nullptr, 0}};
    int c = 0;

    std::stringstream shortOptions;
    for (auto current_option = longOptions; current_option->name != nullptr; ++current_option) {
        if (current_option->val > 32) {
            shortOptions << static_cast<char>(current_option->val);
            if (current_option->has_arg == required_argument) {
                shortOptions << ':';
            } else if (current_option->has_arg == optional_argument) {
                shortOptions << "::";
            }
        }
    }

    bool verbose = false;
    while ((c = getopt_long(argc, argv, shortOptions.str().c_str(), longOptions, nullptr)) != -1) {
        switch (c) {
        case 0:
            break;
        case 'V':
            verbose = true;
            break;
        default:
            printf("Unknown option!\n");
            return 1;
        }
    }

    char current[PATH_MAX];
    if (!getcwd(current, PATH_MAX)) {
        cout << "Can't get current dir name" << endl;
        return 1;
    }
    std::string scurrent = string(current);
    std::string srun = string(argv[0]);
    srun = srun.substr(0, srun.length() - strlen("compose"));

    std::string FIRE_folder;
    if (srun[0] == '/') { // running with full path
        FIRE_folder = "";
    } else { // relative path, using current dir
        FIRE_folder = scurrent + "/";
    }

    if (argc - optind != 3) {
        show_help(longOptions);
        return 1;
    }

    Tables t1;
    std::ifstream f1(argv[optind]);
    f1 >> t1;
    f1.close();
    if (Tables::errorMessage != "") {
        std::cout << "Cannot load table 1 for reason: " << Tables::errorMessage << "\n";
        return 1;
    }

    Tables t2;
    std::ifstream f2(argv[optind + 1]);
    f2 >> t2;
    f2.close();
    if (Tables::errorMessage != "") {
        std::cout << "Cannot load table 2 for reason: " << Tables::errorMessage << "\n";
        return 1;
    }

    std::ofstream out(argv[optind + 2]);
    if (out.fail()) {
        std::cout << "Cannot write to output file" << std::endl;
        return 1;
    }

    if (verbose) {
        std::cout << "!!!\n";
    }

    std::map<std::string, std::string> representations;
    std::map<std::string, std::string> inversed_representations;
    std::map<std::string, std::vector<std::pair<std::string, std::string>>> relations;

    for (auto &[number, integral] : t1.representations) {
        representations.emplace(number, integral);
        inversed_representations.emplace(integral, number);
    }
    for (auto &[number, right] : t1.relations) {
        relations.emplace(representations[number], right);
    }

    for (auto &[number, integral] : t2.representations) {
        representations.emplace(number, integral);
        inversed_representations.emplace(integral, number);
    }
    for (auto &[number, right] : t2.relations) {
        relations.emplace(representations[number], right);
    }

    Tables t;
    for (auto &[integral, number] : inversed_representations) {
        t.representations.emplace_back(std::make_pair(number, integral));
    }
    for (auto &[integral, right] : relations) {
        t.relations.emplace_back(std::make_pair(inversed_representations[integral], right));
    }

    out << t;
    out.close();

    return 0;
}
