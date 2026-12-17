#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
namespace fs = std::filesystem;


std::string get_connector(bool is_last) {
    return is_last ? "└── " : "├── ";
}



void walk(fs::path path = ".", std::string prefix = "") {
        std::vector<std::filesystem::directory_entry> entries;

        // walk path
        for (const auto& entry : fs::directory_iterator(path)) {
            entries.push_back(entry);
        }


        for (size_t i = 0; i < entries.size(); ++i ) {
            bool is_last = (i == entries.size() - 1);
            if (entries[i].is_directory()) {
                std::cout << prefix << get_connector(is_last) << "DIR:" << entries[i].path().filename().string() << '\n';
                walk(entries[i].path(), prefix + (is_last ? "    " : "│   "));
            } else if (entries[i].is_regular_file()) { // if file
                std::cout << prefix << get_connector(is_last) << "File:" << entries[i].path().filename().string() << '\n';
            }

    }
}




int main() {
    // get path
        fs::path path = "."; 


        // walk path
        walk(path);
 
    

    return 0;

}

        