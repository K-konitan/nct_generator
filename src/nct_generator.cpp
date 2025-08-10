#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

#include "csv_changer.hpp"
#include "nct_dropper.hpp"
#include "file_path.hpp"

int main(int argc, char *argv[]){
    if(argc != 3){
        std::cout << "[ERROR] No arguments !" << std::endl;
        return 1;
    }

    csv_changer::CsvChanger csv_changer;
    nct_dropper::NCTDropper nct_dropper;
    

    std::vector<std::vector<float> > p_csv;
    csv_changer.readf(argv[1], p_csv);

    for(size_t i = 0; i < p_csv.size() - 1; i++){
        if(p_csv.at(i).at(1) <= 0.0 /*|| fabs(p_csv.at(i + 1).at(1)) > fabs(p_csv.at(i).at(1))*/){
            p_csv.erase(p_csv.begin() + i + 1, p_csv.end());
            break;
        }
        // printf("%f, %f \n", p_csv.at(i).at(0), p_csv.at(i).at(1));
    }

    p_csv.at(p_csv.size() - 1).at(1) = 0.0;

    std::vector<std::vector<float> > p_nct;
    for(size_t i = 0; i < p_csv.size(); i++){
        p_nct.push_back({p_csv.at(p_csv.size() - 1).at(0) - p_csv.at(i).at(0), -p_csv.at(i).at(1)});
    }


    std::vector<std::vector<float> > n_csv;
    csv_changer.readf(argv[2], n_csv);

    for(size_t i = 0; i < n_csv.size() - 1; i++){
        if(n_csv.at(i).at(1) >= 0.0 /*|| fabs(n_csv.at(i + 1).at(1)) > fabs(n_csv.at(i).at(1))*/){
            n_csv.erase(n_csv.begin() + i + 1, n_csv.end());
            break;
        }
        // printf("%f, %f \n", n_csv.at(i).at(0), n_csv.at(i).at(1));
    }

    n_csv.at(n_csv.size() - 1).at(1) = 0.0;

    std::vector<std::vector<float> > n_nct;
    for(size_t i = 0; i < n_csv.size(); i++){
        n_nct.push_back({n_csv.at(n_csv.size() - 1).at(0) - n_csv.at(i).at(0), -n_csv.at(i).at(1)});
    }
    
    nct_dropper.write(file_path::file_out_path, p_nct, n_nct);
    // csv_changer.writef(file_path::file_out_path+"p", p_nct);
    // csv_changer.writef(file_path::file_out_path+"n", n_nct);

    std::cout << "[INFO] nct generation successful" << std::endl;
    return 0;
}