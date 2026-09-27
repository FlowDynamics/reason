//---------------------------------------------------------------------------

#ifndef NNH
#define NNH
//---------------------------------------------------------------------------

#include <stdio.h>
#include <math.h>

#define N 30              /* Max number of units allowed in net */

#define SIGMOID        1  /* Unit_type is SIGMOID with output = +0.5 to -0.5 */
#define ASYMSIGMOID    2  /* ASYMSIGMOID with output = 0.0 to 1.0 */
//---------------------------------------------------------------------------




//---------------------------------------------------------------------------
//INITIALIZE_GLOBALS();
//GET_NETWORK_CONFIGURATION(char fname[]);
//GET_WEIGHTS(char fname[]);
//DUMP_WEIGHTS(char fname[]);
//CONNECT_LAYERS (int start1, int end1, int start2, int end2);
//INIT_WEIGHTS();
//CLEAR_SLOPES();
float ACTIVATION(float sum);
float ACTIVATION_PRIME(float value);
float ERRFUN (float desired, float actual);
//FORWARD_PASS (float input[]);
//BACKWARD_PASS (float goal[]);
//UPDATE_WEIGHTS();
//TRAIN_ONE_EPOCH();
//TRAIN ( int times, TMemo *Memo1, TLineSeries *Series1 );
//TEST (TMemo *Memo1);
//BUILD_DATA_STRUCTURES (int ninputs, int nhidden, int noutputs);
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#endif
