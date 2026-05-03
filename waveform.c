#include <stdio.h>
#include <math.h>
#include "waveform.h"
#define NOMINAL_RMS 230.0
#define TOLERANCE_PERCENT 10.0
#define CLIPPING_LIMIT 324.9
#define FLAG_CLIPPING 0x01
#define FLAG_OUT_OF_TOLERANCE 0x02



static double getVoltage(WaveformSample *sample, char phase)
{


    if(phase == 'A')
    {
        return sample->phaseA;
    }
    else if(phase == 'B')
    {
        return sample->phaseB;
    }

    return sample->phaseC;
}



void analysePhase(WaveformSample *samples,
                  int count,
                  char phase,
                  PhaseAnalysis *result)
{
    
    
    double sumSquares = 0.0;
    double sum = 0.0;

    result->maxVoltage = getVoltage(samples, phase);
    result->minVoltage = getVoltage(samples, phase);

    result->clippingDetected = 0;
    result->statusFlags = 0;



    for(int i = 0; i < count; i++)
    {
        double voltage = getVoltage(samples + i, phase);

        sumSquares += voltage * voltage;

        sum += voltage;



        if(voltage > result->maxVoltage)
        {
            result->maxVoltage = voltage;
        }

        if(voltage < result->minVoltage)
        {
            result->minVoltage = voltage;
        }

        if(fabs(voltage) >= CLIPPING_LIMIT)
        {
            result->clippingDetected = 1;

            result->statusFlags |= FLAG_CLIPPING;
        }
    }



    result->rms = sqrt(sumSquares / count);

    result->dcOffset = sum / count;

    result->peakToPeak =
            result->maxVoltage - result->minVoltage;

    double lowerLimit =
            NOMINAL_RMS * (1.0 - TOLERANCE_PERCENT / 100.0);

    double upperLimit =
            NOMINAL_RMS * (1.0 + TOLERANCE_PERCENT / 100.0);

            

    if(result->rms >= lowerLimit &&
       result->rms <= upperLimit)
    {
        result->withinTolerance = 1;
    }
    else
    {
        result->withinTolerance = 0;

        result->statusFlags |= FLAG_OUT_OF_TOLERANCE;
    }
}