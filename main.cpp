#include <iostream>
#include <fstream>
#include "json-develop/include/nlohmann/json.hpp"

using json = nlohmann::json;

int main() {
    std::ifstream file("testcases.json");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open testcases.json\n";
        return 1;
    }

    json testcases;
    try {
        file >> testcases;
    } catch (const std::exception& e) {
        std::cerr << "Error parsing JSON: " << e.what() << "\n";
        return 1;
    }

    std::cout << "✅ Successfully loaded JSON!\n";

    // Ensure JSON is an array
    if (!testcases.is_array()) {
        std::cerr << "Error: Root JSON must be an array of testcases.\n";
        return 1;
    }

    // Loop over testcases
    for (size_t i = 0; i < testcases.size(); i++) {
        auto testcase = testcases[i];

        std::cout << "\n--- Test Case " << i << " ---\n";

        if (!testcase.contains("keys")) {
            std::cerr << "Warning: Testcase " << i << " is missing 'keys'\n";
            continue;
        }

        auto keys = testcase["keys"];
        std::cout << "n = " << keys["n"] << ", k = " << keys["k"] << "\n";

        // Loop over entries like "1", "2", "3" ...
        for (auto& [key, val] : testcase.items()) {
            if (key == "keys") continue; // skip keys

            if (!val.contains("base") || !val.contains("value")) {
                std::cerr << "Warning: Entry " << key << " is missing 'base' or 'value'\n";
                continue;
            }

            std::string base = val["base"];
            std::string value = val["value"];
            std::cout << "Index " << key << " => base " << base << ", value " << value << "\n";
        }
    }

    return 0;
}
