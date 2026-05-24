#include <TensorFlowLite.h>

#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/micro/system_setup.h"

// Include Custom header files
#include "constants.h"
#include "model.h"
#include "output_handler.h"


namespace {
  const tflite::Model* model = nullptr;               // Pointer to a Model object, which represents the TF lite model.
  tflite::MicroInterpreter* interpreter = nullptr;    // Pointer to a MicroInterpreter object, which is responsible for running inference on the model
  TfLiteTensor* input = nullptr;    // Pointer to an input tensor, which will hold the input data for the model
  TfLiteTensor* output = nullptr;    // Pointer to an output tensor, which will hold the output data for the model
  int inference_count = 0;         // integer variable indicating the number of inferences performed

  // Tensor arena for input, output, and intermediate tensors
  constexpr int kTensorArenaSize = 4 * 1024; // The size of the tensor arena in Bytes.
  alignas(16) uint8_t tensor_arena[kTensorArenaSize];    // Tensor_arena is an array of type uint8_t, and it is statically allocated
  // and keep it aligned to 16 bytes for CMSIS
}


void setup() {
  // Initialize the target hadware
  tflite::InitializeTarget();

  // Load the TensorFlow Lite model from the sine_model array
  model = tflite::GetModel(sine_model);

  // Check if the model's schema version matches the supported version
  if(model->version() != TFLITE_SCHEMA_VERSION){      
    // Log an error message if the versions don't match
    MicroPrintf(                                     
      "Model provided is schema version %d not equal" 
      "to supported version %d.\n",
      model->version(), TFLITE_SCHEMA_VERSION); 
    

    // Exit the setup function to prevent further issues
    return;
  }

  // Initialize all the operations that TFLM interpreter
  // needs to run the model
  static tflite::AllOpsResolver resolver;

  // Build an interpreter to run the model
  static tflite::MicroInterpreter static_interpreter(
    model, resolver, tensor_arena, kTensorArenaSize);
  interpreter = &static_interpreter;

  // Allocate memory for the model's tensors, from the tensor_arena
  TfLiteStatus allocates_status = interpreter->AllocateTensors();
  if(allocates_status != kTfLiteOk){
    MicroPrintf("Failed to allocate tensors!");
    return;
  }

  // Get pointers to the input and output tensors
  input = interpreter->input(0);
  output = interpreter->output(0);

  // Initialize the inference count
  inference_count = 0;
}



void loop() {
  // Calculate an x value to feed into the model
  float position = static_cast<float>(inference_count) / static_cast<float>(kInferencesPerCycle);
  float x_value = position * kXrange;

  // Place the x_value in the model's input tensor
  input->data.f[0] = x_value;

  // Run inference, and report any error
  TfLiteStatus invoke_status = interpreter->Invoke();
  if(invoke_status != kTfLiteOk){
    MicroPrintf("Inference failed!");
    return;
  }

  // Get the model's prediction
  float y_value = output->data.f[0];

  // Handle the output (control LED brightness)
  HandleOutput(x_value, y_value);

  // Increment the inference_counter, and reset it if we have reached
  // the total number per cycle
  inference_count++;
  if(inference_count >= kInferencesPerCycle) inference_count = 0;

}
