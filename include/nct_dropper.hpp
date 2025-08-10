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
            ofs << "#pragma once\n\n#include <vector>\n#include <nct_params.hpp>\n\nnamespace nct_table{\n\n";
            
            ofs << "inline std::vector<nct::state_vec_t> new_positive_nct = {\n";
            for(size_t i = 0; i < p_data.size(); i++){
                ofs << "    {";
                for(size_t j = 0; j < p_data.at(i).size() - 1; j++){
                    ofs << std::setw(20) << std::right << p_data.at(i).at(j) << ',';
                }
                ofs << std::setw(20) << std::right << p_data.at(i).at(p_data.at(0).size() - 1);
                ofs << "},\n";
            }
            ofs << "};\n\n";

            ofs << "inline std::vector<nct::state_vec_t> new_negative_nct = {" << '\n';
            for(size_t i = 0; i < n_data.size(); i++){
                ofs << "    {";
                for(size_t j = 0; j < n_data.at(i).size() - 1; j++){
                    ofs << std::setw(20) << std::right << n_data.at(i).at(j) << ',';
                }
                ofs << std::setw(20) << std::right << n_data.at(i).at(n_data.at(0).size() - 1);
                ofs << "}," << '\n';
            }
            ofs << "};\n\n}";
        }
    }
};

}