// Facilities.h
// Author: Anup Achhami
// Purpose: Load facilities, search records, and report category statistics.

#pragma once

#include "CampusGraph.h"
#include "HashTable.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class Facilities {
private:
    struct Facility {
        std::string id;
        std::string name;
        std::string building;
        std::string category;
    };

    std::vector<Facility> records;
    std::vector<std::string> categories;
    HashTable table;

    // Validate an uppercase ID containing F and exactly three ASCII digits.
    static bool valid(const std::string& id) {
        return id.size() == 4 &&
               id[0] == 'F' &&
               id.find_first_not_of("0123456789", 1) == std::string::npos;
    }

    // Print every field of one facility.
    static void print(const Facility& facility) {
        std::cout << facility.id << " | "
                  << facility.name << " | "
                  << facility.building << " | "
                  << facility.category << '\n';
    }

public:
    // Validate a record and retain the first accepted category spelling.
    std::string add(const Fields& fields, const CampusGraph& graph) {
        if (fields.size() != 4) {
            return "wrong field count";
        }

        const std::string id = key(fields[0]);
        const std::string name = trim(fields[1]);
        const std::string buildingName = trim(fields[2]);
        const std::string category = trim(fields[3]);

        if (id.empty() || name.empty() ||
            buildingName.empty() || category.empty()) {
            return "empty required field";
        }

        if (!valid(id)) {
            return "invalid ID: expected F plus exactly three digits";
        }

        const std::string building = graph.canonical(buildingName);

        if (building.empty()) {
            return "unknown building " + buildingName;
        }

        if (!table.insert(id, records.size())) {
            return "duplicate ID " + id;
        }

        const std::string categoryKey = key(category);
        auto categoryPosition = std::find_if(
            categories.begin(),
            categories.end(),
            [&](const std::string& existingCategory) {
                return key(existingCategory) == categoryKey;
            }
        );

        if (categoryPosition == categories.end()) {
            categoryPosition = categories.insert(
                categories.end(), category
            );
        }

        records.push_back({
            id, name, building, *categoryPosition
        });

        return "";
    }

    // Display accepted facilities in their original file order.
    void display() const {
        if (records.empty()) {
            std::cout << "No facilities.\n";
        }

        for (const Facility& facility : records) {
            print(facility);
        }

        std::cout << "Total facilities: " << records.size() << '\n';
    }

    // Search by normalized ID using only the custom hash table.
    void search(const std::string& input) const {
        const std::string id = key(input);

        if (!valid(id)) {
            std::cout
                << "Invalid ID: expected F plus exactly three digits.\n";
            return;
        }

        const auto recordIndex = table.find(id);

        if (recordIndex == std::string::npos) {
            std::cout << "Facility not found: " << id << '\n';
            return;
        }

        print(records[recordIndex]);
    }

    // Find every exact name match, ignoring case and outer whitespace.
    void searchByName(const std::string& input) const {
        const std::string wanted = key(input);

        if (wanted.empty()) {
            std::cout << "Name cannot be blank.\n";
            return;
        }

        std::size_t matches = 0;

        for (const Facility& facility : records) {
            if (key(facility.name) == wanted) {
                print(facility);
                ++matches;
            }
        }

        if (matches == 0) {
            std::cout << "No facilities found with name: "
                      << trim(input) << '\n';
        }

        std::cout << "Matches: " << matches << '\n';
    }

    // Find every exact category match in facility file order.
    void searchByCategory(const std::string& input) const {
        const std::string wanted = key(input);

        if (wanted.empty()) {
            std::cout << "Category cannot be blank.\n";
            return;
        }

        std::size_t matches = 0;

        for (const Facility& facility : records) {
            if (key(facility.category) == wanted) {
                print(facility);
                ++matches;
            }
        }

        if (matches == 0) {
            std::cout << "No facilities found in category: "
                      << trim(input) << '\n';
        }

        std::cout << "Matches: " << matches << '\n';
    }

    // Report category counts and percentages using accepted records.
    void categoryReport() const {
        if (records.empty()) {
            std::cout << "No facilities available.\n"
                      << "Total facilities: 0\n";
            return;
        }

        std::cout << "Facility category report\n";

        for (const std::string& category : categories) {
            const std::string wanted = key(category);
            std::size_t count = 0;

            for (const Facility& facility : records) {
                if (key(facility.category) == wanted) {
                    ++count;
                }
            }

            const double percentage =
                100.0 * static_cast<double>(count) /
                static_cast<double>(records.size());

            // Format locally so other output keeps its original formatting.
            std::ostringstream formattedPercentage;
            formattedPercentage << std::fixed
                                << std::setprecision(1)
                                << percentage;

            std::cout << category << " | "
                      << count << " | "
                      << formattedPercentage.str() << "%\n";
        }

        std::cout << "Total facilities: " << records.size() << '\n';
    }

    // Print capacity, entries, and accepted-insertion collision count.
    void diagnostic() const {
        table.diagnostic();
    }
};