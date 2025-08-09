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
    std::vector<std::string> split(const std::string &input, const char delimiter){
        std::istringstream stream(input);
        std::string field;
        std::vector<std::string> result;
        while(getline(stream, field, delimiter)) result.push_back(field);
        return result;
    }

public:
    CsvChanger(){
    }

    void writef(const std::string &file_path, const std::vector<std::vector<float> > &data){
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

    void writed(const std::string &file_path, const std::vector<std::vector<int> > &data){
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

    void readf(const std::string &file_path, std::vector<std::vector<float> > &data){
        std::ifstream ifs(file_path);
        data.clear();
        if(ifs){
            std::string line;
        
            while(getline(ifs, line)){
                std::vector<float> datvec;
                std::vector<std::string> strvec = split(line, ',');
                for(auto &&s : strvec){
                    datvec.push_back(std::stof(s));
                }
                data.push_back(datvec);
            }
        }
    }
};

}