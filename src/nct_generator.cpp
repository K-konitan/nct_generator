#include <iostream>
#include "csv_changer.hpp"
#include "nct_dropper.hpp"
#include "file_path.hpp"

int main(){
    csv_changer::CsvChanger csv_changer;
    nct_dropper::NCTDropper nct_dropper;

    std::vector<std::vector<double>> p_csv;
    csv_changer.readf(file_path::p_csv_file_in_path, p_csv);
    std::vector<std::vector<double>> n_csv;
    csv_changer.readf(file_path::n_csv_file_in_path, n_csv);

    std::vector<std::vector<float>> p_nct;
    for(size_t i = 0; i < p_csv.size(); i++){
        p_csv.push_back({p_csv.at(p_csv.size()-1).at(0) - p_csv.at(i).at(0), });
    }
    std::vector<std::vector<float>> n_nct;





    nct_dropper.write(file_path::file_out_path);
}