#ifndef SIM_BP_H
#define SIM_BP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <cstdint> 
#include <string>  

typedef struct bp_params {
    unsigned long int K;
    unsigned long int M1;
    unsigned long int M2;
    unsigned long int N;
    char* bp_name;
} bp_params;

class bp {
private:
   int* prediction_table_bimodal;
   int* prediction_table_gshare;
   int* prediction_table_chooser; 

public: 
   void original_table_bp(int buffer_length);
   void original_table_gshare(int buffer_length, int global_bits);
   void original_table_chooser(int chooser_bits);
   void bimodal_predictor(int buffer_length_bimodal, uint32_t addr, char outcome, int &misprediction); 
   void print_bimodal_contents(int buffer_length);
   void gshare_predictor(int buffer_length_gshare, int global_bits, uint32_t addr, char outcome, int &misprediction);
   void print_gshare_contents(int buffer_length);
   void hybrid_predictor(int buffer_length_gshare, int buffer_length_bimodal, int global_bits, uint32_t addr, char outcome, int &misprediction, int chooser_bits);
   void print_hybrid_contents(int buffer_length_bimodal, int buffer_length_gshare , int chooser_bits);


};

#endif
