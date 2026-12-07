// c-api-examples/sense-voice-qnn-c-api.c
//
// Copyright (c)  2026  Xiaomi Corporation

//
// This file demonstrates how to run SenseVoice on the Qualcomm QNN backend
// with sherpa-onnx's C API. sherpa-onnx must be built with
// -DSHERPA_ONNX_ENABLE_QNN=ON.
//
// Usage:
//
//   ./sense-voice-qnn-c-api \
//       /path/to/model.so /path/to/tokens.txt /path/to/test.wav \
//       /path/to/libQnnHtp.so
//
// To load or save a context binary, add two more arguments:
//
//   ./sense-voice-qnn-c-api \
//       /path/to/model.so /path/to/tokens.txt /path/to/test.wav \
//       /path/to/libQnnHtp.so /path/to/context.bin /path/to/libQnnSystem.so
//
// If context.bin exists, it is loaded and libQnnSystem.so is required.
// Otherwise it is saved there on the first run.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sherpa-onnx/c-api/c-api.h"

int32_t main(int32_t argc, char *argv[]) {
  if (argc != 5 && argc != 7) {
    fprintf(stderr,
            "Usage: %s model.so tokens.txt test.wav libQnnHtp.so "
            "[context.bin libQnnSystem.so]\n",
            argv[0]);
    return -1;
  }

  const char *model_filename = argv[1];
  const char *tokens_filename = argv[2];
  const char *wav_filename = argv[3];
  const char *backend_lib = argv[4];

  const SherpaOnnxWave *wave = SherpaOnnxReadWave(wav_filename);
  if (wave == NULL) {
    fprintf(stderr, "Failed to read %s\n", wav_filename);
    return -1;
  }

  SherpaOnnxOfflineRecognizerConfig recognizer_config;
  memset(&recognizer_config, 0, sizeof(recognizer_config));
  recognizer_config.decoding_method = "greedy_search";
  recognizer_config.model_config.debug = 1;
  recognizer_config.model_config.num_threads = 1;
  recognizer_config.model_config.provider = "qnn";
  recognizer_config.model_config.tokens = tokens_filename;
  recognizer_config.model_config.sense_voice.model = model_filename;
  recognizer_config.model_config.sense_voice.language = "auto";
  recognizer_config.model_config.sense_voice.use_itn = 1;
  recognizer_config.model_config.sense_voice.qnn_config.backend_lib =
      backend_lib;
  if (argc == 7) {
    recognizer_config.model_config.sense_voice.qnn_config.context_binary =
        argv[5];
    recognizer_config.model_config.sense_voice.qnn_config.system_lib = argv[6];
  }

  const SherpaOnnxOfflineRecognizer *recognizer =
      SherpaOnnxCreateOfflineRecognizer(&recognizer_config);

  if (recognizer == NULL) {
    fprintf(stderr, "Please check your config!\n");
    SherpaOnnxFreeWave(wave);
    return -1;
  }

  const SherpaOnnxOfflineStream *stream =
      SherpaOnnxCreateOfflineStream(recognizer);

  SherpaOnnxAcceptWaveformOffline(stream, wave->sample_rate, wave->samples,
                                  wave->num_samples);
  SherpaOnnxDecodeOfflineStream(recognizer, stream);
  const SherpaOnnxOfflineRecognizerResult *result =
      SherpaOnnxGetOfflineStreamResult(stream);

  fprintf(stderr, "Decoded text: %s\n", result->text);

  SherpaOnnxDestroyOfflineRecognizerResult(result);
  SherpaOnnxDestroyOfflineStream(stream);
  SherpaOnnxDestroyOfflineRecognizer(recognizer);
  SherpaOnnxFreeWave(wave);

  return 0;
}
