/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>

namespace app {

class Application {
public:
    int run(const std::string& capture_path = {}, bool capture_cat = false,
            bool capture_choose = false, bool capture_help = false,
            const std::string& reaction = {}, bool capture_hugo = false);
};

} // namespace app
