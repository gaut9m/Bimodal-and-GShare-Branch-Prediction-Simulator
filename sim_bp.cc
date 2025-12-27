#include <iostream>     
#include <cstdlib>      
#include <cstring>     
#include <cmath>        
#include <cstdint>     
#include <string>       
#include "sim_bp.h"     

using namespace std;

int global_register;

void bp::original_table_bp(int buffer_length_bimodal) {
    prediction_table_bimodal = new int[(int)pow(2, buffer_length_bimodal)];
    for (int i = 0; i < (int)pow(2, buffer_length_bimodal); i++) {
        prediction_table_bimodal[i] = 2;  
    }
}

void bp::original_table_gshare(int buffer_length_gshare, int global_bits)
{
    prediction_table_gshare = new int[1 << buffer_length_gshare];
    for (int i = 0; i < (1 << buffer_length_gshare); i++) {
        prediction_table_gshare[i] = 2;  
    }
    global_register = 0;
}

void bp::original_table_chooser(int chooser_bits)
{
    prediction_table_chooser = new int[1 << chooser_bits];
    for (int i = 0; i < (1 << chooser_bits); i++)
    {
        prediction_table_chooser[i]=1;
    }

}


void bp::bimodal_predictor(int buffer_length_bimodal, uint32_t addr, char outcome, int &misprediction) {
    addr = addr >> 2;

    string binary_num = ""; 
    for (int i = 31; i >= 0; i--) {
        if ((addr >> i) & 1) {
        binary_num += '1';
        } else {
        binary_num += '0';
        }

    }

    string last_m_digits = binary_num.substr(32 - buffer_length_bimodal);
    
    int index = stoi(last_m_digits, nullptr, 2);
    
    int original_prediction;
    if (prediction_table_bimodal[index] >= 2) {
        original_prediction = 1;
    } else {
        original_prediction = 0;
    }


    if ((outcome == 't' && original_prediction == 0) || (outcome == 'n' && original_prediction == 1)) {
        misprediction++; 
    }

    if (outcome == 't') { 
        if (prediction_table_bimodal[index] < 3) prediction_table_bimodal[index]++;
    } else { 
        if (prediction_table_bimodal[index] > 0) prediction_table_bimodal[index]--; 
    }
}

void bp::gshare_predictor(int buffer_length_gshare, int global_bits, uint32_t addr, char outcome, int &misprediction) {
    addr = addr >> 2;

    string binary_num = ""; 
    for (int i = 31; i >= 0; i--) {
        if ((addr >> i) & 1) {
            binary_num += '1';
        } else {
            binary_num += '0';
        }
    }

    string last_m_digits = binary_num.substr(32 - buffer_length_gshare);
    

    string branch_history_binary = "";
    for (int i = global_bits - 1; i >= 0; i--) {
        if ((global_register >> i) & 1) {
            branch_history_binary += '1';
        } else {
            branch_history_binary += '0';
        }
    }

    string xor_index = "";
    for (int i = 0; i < global_bits; i++) {
        if (last_m_digits[i] == branch_history_binary[i]) {
            xor_index =xor_index+ '0';
        } else {
            xor_index =xor_index +'1';
            }

    }
    xor_index =xor_index + last_m_digits.substr(global_bits);

    int index = stoi(xor_index, nullptr, 2);

    int original_prediction;
    if (prediction_table_gshare[index] >= 2) {
        original_prediction = 1;
    } else {
        original_prediction = 0;
    }



    if ((outcome == 't' && original_prediction == 0) || (outcome == 'n' && original_prediction == 1)) {
        misprediction++; 
    }

    if (outcome == 't') { 
        if (prediction_table_gshare[index] < 3) prediction_table_gshare[index]++;
    } else { 
        if (prediction_table_gshare[index] > 0) prediction_table_gshare[index]--; 
    }

    global_register = global_register >> 1;

    if (outcome == 't') {
        global_register |= (1 << (global_bits - 1));
    }
}

void bp::hybrid_predictor(int buffer_length_gshare, int buffer_length_bimodal, int global_bits, uint32_t addr, char outcome, int &misprediction, int chooser_bits) {
    addr = addr >> 2; 

    string binary_num_bimodal = ""; 
    for (int i = 31; i >= 0; i--) {
        if ((addr >> i) & 1) {
            binary_num_bimodal += '1';
        } else {
            binary_num_bimodal += '0';
        }
    }

    string last_m_digits_bimodal = binary_num_bimodal.substr(32 - buffer_length_bimodal);

    int bimodal_index = stoi(last_m_digits_bimodal, nullptr, 2);
    int bimodal_prediction;
    if (prediction_table_bimodal[bimodal_index] >= 2) {
        bimodal_prediction = 1;
    } else {
        bimodal_prediction = 0;
    }


    string binary_num_gshare = ""; 
    for (int i = 31; i >= 0; i--) {
        if ((addr >> i) & 1) {
            binary_num_gshare += '1';
        } else {
            binary_num_gshare += '0';
    }
}

    string last_m_digits_gshare = binary_num_gshare.substr(32 - buffer_length_gshare);

    string branch_history_binary = "";
    for (int i = global_bits - 1; i >= 0; i--) {
        if ((global_register >> i) & 1) {
            branch_history_binary += '1';
        } else {
            branch_history_binary += '0';
        }
    }

    string xor_index = "";
    for (int i = 0; i < global_bits; i++) {
        if (last_m_digits_gshare[i] == branch_history_binary[i]) {
            xor_index += '0';
         } else {
            xor_index += '1';
        }
    }
    xor_index += last_m_digits_gshare.substr(global_bits);

    int gshare_index = stoi(xor_index, nullptr, 2);
    int gshare_prediction;
    if (prediction_table_gshare[gshare_index] >= 2) {
        gshare_prediction = 1;
    } else {
        gshare_prediction = 0;
    }


    string last_k_digits = binary_num_bimodal.substr(32 - chooser_bits);
    int chooser_index = stoi(last_k_digits, nullptr, 2);
    int select_gshare_bimodal = 0;
    int final_prediction;
    if (prediction_table_chooser[chooser_index] >= 2) {
        final_prediction = gshare_prediction;
        select_gshare_bimodal = 1;
    } else {
        final_prediction = bimodal_prediction;
        select_gshare_bimodal = 0;
    }

    int actual_outcome;
    if (outcome == 't') {
        actual_outcome = 1;
    } else {
        actual_outcome = 0;
    }


    
    if (final_prediction != actual_outcome) {
        misprediction++;
    }

    bool gshare;
    if (gshare_prediction == actual_outcome) {
        gshare = true;
    } else {
        gshare = false;
    }

    bool bimodal;
    if (bimodal_prediction == actual_outcome) {
        bimodal = true;
    } else {
        bimodal = false;
    }


    if (gshare && !bimodal) {
        if (prediction_table_chooser[chooser_index] < 3)
            prediction_table_chooser[chooser_index]++;
    } else if (!gshare && bimodal) {
        if (prediction_table_chooser[chooser_index] > 0)
            prediction_table_chooser[chooser_index]--;
    }

    if (select_gshare_bimodal == 1) { 
        if (outcome == 't') {
            if (prediction_table_gshare[gshare_index] < 3)
                prediction_table_gshare[gshare_index]++;
        } else {
            if (prediction_table_gshare[gshare_index] > 0)
                prediction_table_gshare[gshare_index]--;
        }
        global_register = global_register >> 1;
        if (outcome == 't') {
            global_register |= (1 << (global_bits - 1));
            }
    } else { 
        if (outcome == 't') {
            if (prediction_table_bimodal[bimodal_index] < 3)
                prediction_table_bimodal[bimodal_index]++;
        } else {
            if (prediction_table_bimodal[bimodal_index] > 0)
                prediction_table_bimodal[bimodal_index]--;
        }
        global_register = global_register >> 1;
        if (outcome == 't') {
            global_register |= (1 << (global_bits - 1));
        }
    }

    
}




void bp::print_bimodal_contents(int buffer_length) {
    cout<<"FINAL BIMODAL CONTENTS\n";
    for (int i = 0; i < (int)pow(2, buffer_length); i++) {
        cout << " " << i << "\t" << prediction_table_bimodal[i] << endl;
    }
}

void bp::print_gshare_contents(int buffer_length) {
    cout << "FINAL GSHARE CONTENTS" << endl;
    for (int i = 0; i < (1 << buffer_length); i++) {
        cout << " " << i << "\t" << prediction_table_gshare[i] << endl;
    }
}

void bp::print_hybrid_contents(int buffer_length_bimodal, int buffer_length_gshare, int chooser_bits) {
    cout << "FINAL CHOOSER CONTENTS" << endl;
    for (int i = 0; i < (1 << chooser_bits); i++) {
        cout << " " << i << "\t" << prediction_table_chooser[i] << endl;
    }
    cout << "FINAL GSHARE CONTENTS" << endl;
    for (int i = 0; i < (1 << buffer_length_gshare); i++) {
        cout << " " << i << "\t" << prediction_table_gshare[i] << endl;
    }
    cout<<"FINAL BIMODAL CONTENTS\n";
    for (int i = 0; i < (int)pow(2, buffer_length_bimodal); i++) {
        cout << " " << i << "\t" << prediction_table_bimodal[i] << endl;
    }

}



int main(int argc, char *argv[]) {
    FILE *FP;              
    char *trace_file;       
    bp_params params;       
    char outcome;           
    unsigned long int addr;

    if (!(argc == 4 || argc == 5 || argc == 7)) {
        printf("Error: Wrong number of inputs:%d\n", argc - 1);
        exit(EXIT_FAILURE);
    }

    params.bp_name = argv[1];

    if (strcmp(params.bp_name, "bimodal") == 0) { // Bimodal
        if (argc != 4) {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.M2 = strtoul(argv[2], NULL, 10);
        trace_file = argv[3];
        printf("COMMAND\n%s %s %lu %s\n", argv[0], params.bp_name, params.M2, trace_file);
    } else if (strcmp(params.bp_name, "gshare") == 0) { // Gshare
        if (argc != 5) {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.M1 = strtoul(argv[2], NULL, 10);
        params.N = strtoul(argv[3], NULL, 10);
        trace_file = argv[4];
        printf("COMMAND\n%s %s %lu %lu %s\n", argv[0], params.bp_name, params.M1, params.N, trace_file);
    } else if (strcmp(params.bp_name, "hybrid") == 0) { // Hybrid
        if (argc != 7) {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.K = strtoul(argv[2], NULL, 10);
        params.M1 = strtoul(argv[3], NULL, 10);
        params.N = strtoul(argv[4], NULL, 10);
        params.M2 = strtoul(argv[5], NULL, 10);
        trace_file = argv[6];
        printf("COMMAND\n%s %s %lu %lu %lu %lu %s\n", argv[0], params.bp_name, params.K, params.M1, params.N, params.M2, trace_file);
    } else {
        printf("Error: Wrong branch predictor name:%s\n", params.bp_name);
        exit(EXIT_FAILURE);
    }

    
   FP = fopen(trace_file, "r");
   if (FP == NULL) {
       printf("Error: Unable to open file %s\n", trace_file);
       exit(EXIT_FAILURE);
   }

   bp branchpredictor;
    if (strcmp(params.bp_name, "bimodal") == 0) {
        branchpredictor.original_table_bp(params.M2);
    } else if (strcmp(params.bp_name, "gshare") == 0) {
        branchpredictor.original_table_gshare(params.M1, params.N);
    }
    if(strcmp(params.bp_name, "hybrid") == 0){
        branchpredictor.original_table_bp(params.M2);         
        branchpredictor.original_table_gshare(params.M1, params.N); 
        branchpredictor.original_table_chooser(params.K);
    }

    int total_predictions = 0;
    int total_mispredictions = 0;

    char str[2]; 
    while (fscanf(FP, "%lx %s", &addr, str) != EOF) {
        outcome = str[0];

        total_predictions++;

        int misprediction = 0;  

        if (strcmp(params.bp_name, "bimodal") == 0) {
            branchpredictor.bimodal_predictor(params.M2, addr, outcome, misprediction);
        } else if (strcmp(params.bp_name, "gshare") == 0) {
            branchpredictor.gshare_predictor(params.M1, params.N, addr, outcome, misprediction);
        }
        else if (strcmp(params.bp_name, "hybrid") == 0)
        {
            branchpredictor.hybrid_predictor(params.M1, params.M2, params.N, addr, outcome, misprediction, params.K);
        }

        total_mispredictions += misprediction;
    }

    fclose(FP); 

    double misprediction_rate = ((double)total_mispredictions / total_predictions) * 100.0;

    printf("OUTPUT\n");
    printf(" number of predictions:    %d\n", total_predictions);
    printf(" number of mispredictions: %d\n", total_mispredictions);
    printf(" misprediction rate:       %.2f%%\n", misprediction_rate);

    if (strcmp(params.bp_name, "bimodal") == 0) {
        branchpredictor.print_bimodal_contents(params.M2);
    } else if (strcmp(params.bp_name, "gshare") == 0) {
        branchpredictor.print_gshare_contents(params.M1);
     } else if (strcmp(params.bp_name,"hybrid") == 0){
         branchpredictor.print_hybrid_contents(params.M2, params.M1, params.K);
     }


    return 0;
}
