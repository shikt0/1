#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"
int main(int argc, char *argv[])
{
    if(argc != 2)
    {

        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    int sampleCount = 0;

    WaveformSample  *samples = loadCSV(argv[1],&sampleCount);

    if(samples== NULL)
    {
        
        printf("Failed to load CSV file\n");
        return 1;
    }



    PhaseAnalysis phaseA;
    PhaseAnalysis phaseB;
    PhaseAnalysis phaseC;




    analysePhase(samples, sampleCount, 'A', &phaseA);
    analysePhase(samples, sampleCount, 'B', &phaseB);
    analysePhase(samples, sampleCount, 'C', &phaseC);


    writeResults("results.txt",
                 phaseA,
                 phaseB,
                 phaseC);

    free(samples);

    printf("Analysis complete.\n");
    printf("Results written to results.txt\n");
    return 0;
}