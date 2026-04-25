#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>


#define SENSOR_COUNT 3
#define LOG_FILE "temperature.txt"

//Model : Holds temprerature value and threshold
struct Model;

// View : Displays temperature data and logs it
typedef void(*ViewUpdateFunc)(float[],int);
void displayTemperature(float temperatures[], int count);
void logTemperature(float temperatures[], int count);

// Controller : Updates model and view
struct Controller;
void checkThreshold(Controller* controller);
void updateTempreratures(Controller * controller, float temperatures);

// Utility functions
float readTemperatureSensors(float temperatures);

// user interface 
void setThreshold(Model* model);

typedef struct Model{
    float temperature[SENSOR_COUNT];
    float upperthreshol;
    float lowerthreshold;
    
}Model;


void displayTemperature(float temperatures[], int count){
    printf("Current Temperatures : \n");
    for(int i = 0; i< count; i++){
        printf("Sensor %d : %.2f\n", i+1, temperatures[i]);
    }
    printf("\n");
}


void logTemperature(float temperatures[], int count){
    FILE *fp = fopen(LOG_FILE,"a");
    if(fp == NULL){
        printf("ERROR: Could not open log file\n");
        return;
    }
    
    for(int i= 0,i<count;i++){
        fprintf(fp, "%.2f ", temperatures[i]);
    }
    printf(fp, "\n");
    fclose(fp);
}
