#pragma once

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include <ctime>

namespace csv_changer{

class CsvChanger{
private:
    std::vector<std::string> split(std::string &input, char delimiter){
        std::istringstream stream(input);
        std::string field;
        std::vector<std::string> result;
        while(getline(stream, field, delimiter)) result.push_back(field);
        return result;
    }

public:
    CsvChanger(){
    }

    void writef(std::string file_path, std::vector<std::vector<double>> &data){
        std::time_t t = std::time(nullptr);
        std::tm* now = std::localtime(&t);
        
        std::ofstream ofs(file_path+'_'+std::to_string(now->tm_year)+'-'+std::to_string(now->tm_mon + 1)+'-'+std::to_string(now->tm_mday)
        +'-'+std::to_string(now->tm_hour)+'-'+std::to_string(now->tm_min)+'-'+std::to_string(now->tm_sec)+".csv");
        
        if(ofs){
            for(size_t i = 0; i < data.size(); i++){
                for(size_t j = 0; j < data.at(i).size(); j++){
                    ofs << std::setw(10) << std::right << data.at(i).at(j) << ',';
                }
                ofs << std::endl;
            }
        }
    }

    void writed(std::string file_path, std::vector<std::vector<int>> &data){
        std::time_t t = std::time(nullptr);
        std::tm* now = std::localtime(&t);
        
        std::ofstream ofs(file_path+'_'+std::to_string(now->tm_year)+'-'+std::to_string(now->tm_mon + 1)+'-'+std::to_string(now->tm_mday)
        +'-'+std::to_string(now->tm_hour)+'-'+std::to_string(now->tm_min)+'-'+std::to_string(now->tm_sec)+".csv");
        
        if(ofs){
            for(size_t i = 0; i < data.size(); i++){
                for(size_t j = 0; j < data.at(i).size(); j++){
                    ofs << std::setw(10) << std::right << data.at(i).at(j) << ',';
                }
                ofs << std::endl;
            }
        }
    }

    void readf(std::string file_path, std::vector<std::vector<double>> &data){
        std::ifstream ifs(file_path+".csv");
        data.clear();
        if(ifs){
            std::string line;
        
            while(getline(ifs, line)){
                std::vector<double> datvec;
                std::vector<std::string> strvec = split(line, ',');
                for(auto &&s : strvec){
                    datvec.push_back(std::stod(s));
                }
                data.push_back(datvec);
            }
        }
    }
};

}