#ifndef WAVEFORM_H
#define WAVEFORM_H
#include <stdint.h>

typedef struct
{


    double timestamp;
    double phaseA;
    double phaseB;
    double phaseC;
    double current;
    double frequency;
    double powerFactor;
    double thd;
} WaveformSample;

typedef struct
{


    double rms;
    double peakToPeak;
    double dcOffset;

    int clippingDetected;
    int withinTolerance;

    double maxVoltage;
    double minVoltage;

    uint8_t statusFlags;

} PhaseAnalysis;



void analysePhase(WaveformSample *samples,
                  int count,
                  char phase,
                  PhaseAnalysis *result);

#endif