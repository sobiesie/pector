/** @file pector.c
 * @brief pector
 *
 * @mainpage Percussive signals detECTOR: pector
 *
 * @section intro_sec Introduction
 * Pector is a C application / library for detecting percussive sounds in a signal * 
 * 
 * @section configuration Pector's configuration
 * 
 * The configuration of pector is set at compile time.   
 * 
 * @secreflist
 * 
 **/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>

#include "pector_stream_processor.h"

static Pector_Config* active_config = NULL;

float pector_parse_float_option(const char* name, const char* value){
    char* end = NULL;
    errno = 0;
    float parsed = strtof(value, &end);

    if(errno != 0 || end == value || *end != '\0'){
        fprintf(stderr,"Invalid value for %s: %s\n",name,value);
        exit(-11);
    }

    return parsed;
}

void pector_print_help(const char* message, int status){
    fprintf(stderr,"%s",message);
    fprintf(stderr,"\n\tpector_c [options] [audio.raw | on clap] \n");
    fprintf(stderr,"\t\tIf a name of a raw file is given, it is analyzed. A raw audio file should contain mono f32 samples\n");
    fprintf(stderr,"\t\tIf nothing is given, samples are read from STDIN \n");
    fprintf(stderr,"\t\tIf on clap is given, the percussion detector waits for a double clap and then exits.\n");
    fprintf(stderr,"\n\tOptions:\n");
    fprintf(stderr,"\t\t--debug, -v                         Print input levels and clap rejection reasons to STDERR.\n");
    fprintf(stderr,"\t\t--onset-threshold VALUE             Set percussive onset threshold. Default: 90.0\n");
    fprintf(stderr,"\t\t--silence-threshold-db VALUE        Set minimum loudness in dB. Default: -15.0\n");
    fprintf(stderr,"\t\t--min-onset-gap-seconds VALUE       Set minimum time between accepted onsets. Default: 0.1\n");
    fprintf(stderr,"\t\t--max-clap-gap-seconds VALUE        Set maximum time between claps in a double clap. Default: 0.45\n");
    exit(status);
}

void pector_exit_after_double_clap_handler(float onset_time_0,float onset_time_1,float onset_time_2,float onset_time_3, float loudness, float onset_value){
    //calculate if it a double triple or quad onset
    float max_time_between_onsets = active_config == NULL ? 0.45f : active_config->max_clap_gap;
    float delta_0_1 = onset_time_0 - onset_time_1;
   
    bool double_onset = delta_0_1 < max_time_between_onsets;
    //printf("%.3f\n",delta_0_1);
    (void) onset_time_3;
    (void) onset_time_2;
    (void) loudness;
    (void) onset_value;

    if(double_onset)
        exit(0);
}

int main(int argc, const char* argv[]){
    
    Pector_Config* config = pector_config_default();
    Pector_Stream_Processor* processor;
    const char* args[3];
    int arg_count = 0;

    for(int i = 1; i < argc; i++){
        if(strcmp(argv[i], "--debug") == 0 || strcmp(argv[i], "-v") == 0){
            config->verbose = true;
        }else if(strcmp(argv[i], "--onset-threshold") == 0 && i + 1 < argc){
            const char* option = argv[i];
            config->onset_threshold = pector_parse_float_option(option, argv[++i]);
        }else if(strcmp(argv[i], "--silence-threshold-db") == 0 && i + 1 < argc){
            const char* option = argv[i];
            config->silence_threshold = pector_parse_float_option(option, argv[++i]);
        }else if(strcmp(argv[i], "--min-onset-gap-seconds") == 0 && i + 1 < argc){
            const char* option = argv[i];
            config->minimum_inter_onset_time = pector_parse_float_option(option, argv[++i]);
        }else if(strcmp(argv[i], "--max-clap-gap-seconds") == 0 && i + 1 < argc){
            const char* option = argv[i];
            config->max_clap_gap = pector_parse_float_option(option, argv[++i]);
        }else if(strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0){
            pector_print_help("", 0);
        }else if(arg_count < 3){
            args[arg_count] = argv[i];
            arg_count++;
        }else{
            pector_print_help("Invalid number of command line arguments.", -10);
        }
    }

    if(config->verbose){
        fprintf(stderr,"pector_c debug mode enabled\n");
        fprintf(stderr,"sample_rate=%zuHz block_size=%zu onset_threshold=%.2f silence_threshold=%.2fdB min_gap=%.2fs max_clap_gap=%.2fs\n",
            config->audio_sample_rate,
            config->audio_block_size,
            config->onset_threshold,
            config->silence_threshold,
            config->minimum_inter_onset_time,
            config->max_clap_gap);
    }

    active_config = config;

    if(arg_count == 0){
        //fprintf(stdout,"Running pector, reading samples from STDIN \n");
        processor = pector_stream_processor_new(config,NULL,NULL);
        pector_stream_processor_process(processor);
        pector_stream_processor_destroy(processor);
    }else if (arg_count == 1){
        //fprintf(stdout,"Running pector, reading samples from %s \n",argv[1]);
        processor = pector_stream_processor_new(config,args[0],NULL);
        pector_stream_processor_process(processor);
        pector_stream_processor_destroy(processor);
    }else if (arg_count == 2 && strcmp(args[0], "on") == 0 && strcmp(args[1], "clap") == 0){
        processor = pector_stream_processor_new(config,NULL,pector_exit_after_double_clap_handler);
        pector_stream_processor_process(processor);
        pector_stream_processor_destroy(processor);
        if(config->verbose){
            fprintf(stderr,"Input ended before a double clap was detected.\n");
        }
        return 2;
    }else{
        pector_print_help("Invalid number of command line arguments.", -10);
    }

    return 0;
}
