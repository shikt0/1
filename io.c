#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"
WaveformSample* loadCSV(const char *filename,
                        int *count)
{
    
    
    FILE *file = fopen(filename, "r");



    if(file == NULL)
    {
        return NULL;
    }



    char line[512];


    fgets(line, sizeof(line), file);

    int capacity = 1000;

    WaveformSample *samples =
            malloc(capacity * sizeof(WaveformSample));



    if(samples == NULL)
    {
        fclose(file);
        return NULL;
    }

    *count = 0;



    while(fgets(line, sizeof(line), file))
    {


        if(*count >= capacity)
        {
            capacity *= 2;

            WaveformSample *temp =
                    realloc(samples,
                            capacity *
                            sizeof(WaveformSample));

            if(temp == NULL)
            {
                free(samples);
                fclose(file);
                return NULL;
            }

            samples = temp;
        }



        WaveformSample *sample = samples + (*count);

        sscanf(line,
               "%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf",
               &sample->timestamp,
               &sample->phaseA,
               &sample->phaseB,
               &sample->phaseC,
               &sample->current,
               &sample->frequency,
               &sample->powerFactor,
               &sample->thd);

        (*count)++;
    }

    fclose(file);

    return samples;
}



void writeResults(const char *filename,
                  PhaseAnalysis a,
                  PhaseAnalysis b,
    
                  PhaseAnalysis c)
{


    FILE *file = fopen(filename, "w");

    if(file == NULL)
    {
        printf("Could not create results file\n");
        return;
    }

    fprintf(file,
            "POWER QUALITY ANALYSIS REPORT\n\n");

    fprintf(file,
            "====================================\n");

    fprintf(file,
            "PHASE A\n");

    fprintf(file,
            "RMS Voltage: %.2f V\n",
            a.rms);

    fprintf(file,
            "Peak-to-Peak Voltage: %.2f V\n",
            a.peakToPeak);

    fprintf(file,
            "DC Offset: %.4f V\n",
            a.dcOffset);

    fprintf(file,
            "Max Voltage: %.2f V\n",
            a.maxVoltage);

    fprintf(file,
            "Min Voltage: %.2f V\n",
            a.minVoltage);

    fprintf(file,
            "Clipping Detected: %s\n",
            a.clippingDetected ? "YES" : "NO");

    fprintf(file,
            "Within Tolerance: %s\n",
            a.withinTolerance ? "YES" : "NO");

    fprintf(file,
            "Status Flags: %u\n\n",
            a.statusFlags);

    fprintf(file,
            "====================================\n");

    fprintf(file,
            "PHASE B\n");

    fprintf(file,
            "RMS Voltage: %.2f V\n",
            b.rms);

    fprintf(file,
            "Peak-to-Peak Voltage: %.2f V\n",
            b.peakToPeak);

    fprintf(file,
            "DC Offset: %.4f V\n",
            b.dcOffset);



    fprintf(file,
            "Max Voltage: %.2f V\n",
            b.maxVoltage);

    fprintf(file,
            "Min Voltage: %.2f V\n",
            b.minVoltage);

            

    fprintf(file,
            "Clipping Detected: %s\n",
            b.clippingDetected ? "YES" : "NO");

    fprintf(file,
            "Within Tolerance: %s\n",
            b.withinTolerance ? "YES" : "NO");

    fprintf(file,
            "Status Flags: %u\n\n",
            b.statusFlags);

    fprintf(file,
            "====================================\n");

    fprintf(file,
            "PHASE C\n");

    fprintf(file,
            "RMS Voltage: %.2f V\n",
            c.rms);

    fprintf(file,
            "Peak-to-Peak Voltage: %.2f V\n",
            c.peakToPeak);

    fprintf(file,
            "DC Offset: %.4f V\n",
            c.dcOffset);

    fprintf(file,
            "Max Voltage: %.2f V\n",
            c.maxVoltage);

    fprintf(file,
            "Min Voltage: %.2f V\n",
            c.minVoltage);

    fprintf(file,
            "Clipping Detected: %s\n",
            c.clippingDetected ? "YES" : "NO");

    fprintf(file,
            "Within Tolerance: %s\n",
            c.withinTolerance ? "YES" : "NO");

    fprintf(file,
            "Status Flags: %u\n\n",
            c.statusFlags);

    fclose(file);
}