#pragma once

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include <ctime>

namespace nct_dropper{

class NCTDropper{
private:
    std::vector<std::string> split(const std::string &input, const char delimiter){
        std::istringstream stream(input);
        std::string field;
        std::vector<std::string> result;
        while(getline(stream, field, delimiter)) result.push_back(field);
        return result;
    }

public:
    void write(const std::string &file_path, const std::vector<std::vector<float> > &p_data, const std::vector<std::vector<float> > &n_data){
        std::time_t t = std::time(nullptr);
        std::tm* now = std::localtime(&t);
        
        std::ofstream ofs(file_path+'_'+std::to_string(now->tm_year)+'-'+std::to_string(now->tm_mon + 1)+'-'+std::to_string(now->tm_mday)
        +'-'+std::to_string(now->tm_hour)+'-'+std::to_string(now->tm_min)+'-'+std::to_string(now->tm_sec)+".hpp");
        
        if(ofs){
            ofs << "#pragma once\n\n#include <array>\n\nnamespace nct_table::new_nct_table{\n\n";
            
            ofs << "inline constexpr std::array<float, " << p_data.size() << "> p_error{";
            for(size_t i = p_data.size() - 1; i > 0; i--){
                ofs << std::setw(20) << std::right << p_data.at(i).at(0) << ',';
            }
            ofs << std::setw(20) << std::right << p_data.at(0).at(0) << "};\n";
            ofs << "inline constexpr std::array<float, " << p_data.size() << "> p_vel{";
            for(size_t i = p_data.size() - 1; i > 0; i--){
                ofs << std::setw(20) << std::right << p_data.at(i).at(1) << ',';
            }
            ofs << std::setw(20) << std::right << p_data.at(0).at(1) << "};\n";
            ofs << "inline constexpr std::array<float, " << n_data.size() << "> n_error{";
            for(size_t i = 0; i < n_data.size() - 1; i++){
                ofs << std::setw(20) << std::right << n_data.at(i).at(0) << ',';
            }
            ofs << std::setw(20) << std::right << n_data.at(n_data.size() - 1).at(0) << "};\n";
            ofs << "inline constexpr std::array<float, " << n_data.size() << "> n_vel{";
            for(size_t i = 0; i < n_data.size() - 1; i++){
                ofs << std::setw(20) << std::right << n_data.at(i).at(1) << ',';
            }
            ofs << std::setw(20) << std::right << n_data.at(n_data.size() - 1).at(1) << "};\n";

            ofs << "\n}";
        }
    }
};

}