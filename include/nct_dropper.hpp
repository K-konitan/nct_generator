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
        std::vector<std::string> split(std::string &input, char delimiter){
            std::istringstream stream(input);
            std::string field;
            std::vector<std::string> result;
            while(getline(stream, field, delimiter)) result.push_back(field);
            return result;
        }

    public:
        void write(std::string file_path, std::vector<std::vector<float>> &p_data, std::vector<std::vector<float>> &n_data){
            std::time_t t = std::time(nullptr);
            std::tm* now = std::localtime(&t);
            
            std::ofstream ofs(file_path+'_'+std::to_string(now->tm_year)+'-'+std::to_string(now->tm_mon + 1)+'-'+std::to_string(now->tm_mday)
            +'-'+std::to_string(now->tm_hour)+'-'+std::to_string(now->tm_min)+'-'+std::to_string(now->tm_sec)+".hpp");
            
            if(ofs){
                ofs << "#pragma once" << std::endl << "#include <vector>" << std::endl << "#include nct_params.hpp" << std::endl << std::endl << "namespace nct{" << std::endl << "std::vector<std::vector<nct::state_vec_t>> new_nct = {" << std::endl;
                
                ofs << "inline std::vector<nct::state_vec_t> new_positive_nct = {" << '\n';
                for(size_t i = 0; i < p_data.size(); i++){
                    ofs << "    {";
                    for(size_t j = 0; j < p_data.at(i).size(); j++){
                        ofs << std::setw(20) << std::right << p_data.at(i).at(j) << ',';
                    }
                    ofs << std::setw(20) << std::right << p_data.at(i).at(p_data.at(i).size()-1) << "}," << '\n';
                }

                ofs << "inline std::vector<nct::state_vec_t> new_negative_nct = {" << '\n';
                for(size_t i = 0; i < n_data.size(); i++){
                    ofs << "    {";
                    for(size_t j = 0; j < n_data.at(i).size(); j++){
                        ofs << std::setw(20) << std::right << n_data.at(i).at(j) << ',';
                    }
                    ofs << std::setw(20) << std::right << n_data.at(i).at(n_data.at(i).size()-1) << "}," << '\n';
                }
            }
        }
};

}