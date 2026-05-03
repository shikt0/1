#ifndef IO_H
#define IO_H
#include "waveform.h"
WaveformSample* loadCSV(const char *filename,
                        int *count);
void writeResults(const char *filename,
                  PhaseAnalysis a,
                  PhaseAnalysis b,
                  PhaseAnalysis c);
#endif