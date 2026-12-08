/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#include "app.h"

int main(int argc, char** argv) {
    app::Application application;
    if (argc == 3 && std::string(argv[1]) == "--capture") {
        return application.run(argv[2]);
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-cat") {
        return application.run(argv[2], true);
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-hugo") {
        return application.run(argv[2], false, false, false, {}, true);
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-hugo-choose") {
        return application.run(argv[2], false, true, false, {}, true);
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-choose") {
        return application.run(argv[2], false, true);
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-help") {
        return application.run(argv[2], false, false, true);
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-call-dog") {
        return application.run(argv[2], false, false, false, "dog-call");
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-call-cat") {
        return application.run(argv[2], false, false, false, "cat-call");
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-dizzy-dog") {
        return application.run(argv[2], false, false, false, "dog-dizzy");
    }
    if (argc == 3 && std::string(argv[1]) == "--capture-dizzy-cat") {
        return application.run(argv[2], false, false, false, "cat-dizzy");
    }
    if (argc == 3) {
        const std::string option = argv[1];
        constexpr const char* prefix = "--capture-hugo-";
        if (option.rfind(prefix, 0) == 0) {
            return application.run(argv[2], false, false, false,
                                   "hugo-" + option.substr(std::string(prefix).size()));
        }
    }
    return application.run();
}
