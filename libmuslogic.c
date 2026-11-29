/*
  This library soon can be easily compiled and used as a command-line
  tool until the full program realization (with GUI) is ready.

  The library is entirely Free Software and licensed under GNU GPLv3.
  The license text is in the repository.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define WIRES_IN_MAX      200
#define WIRES_OUT_MAX     200
#define WIRES_NEW_OUT_MAX 200
#define GATES_MAX         200

enum gate_type
{
  GATE_NOT,
  GATE_AND,
  GATE_OR,
  GATE_XOR
};

struct Gate
{
  enum gate_type gate_type;
  uint8_t wire_in1;
  uint8_t wire_in2;
  uint8_t wire_out;
};

struct Context
{
  uint8_t wires_in[WIRES_IN_MAX];
  uint8_t wires_out[WIRES_OUT_MAX];
  uint8_t wires_new_out[WIRES_NEW_OUT_MAX];
  uint8_t wire_counter;
  uint8_t gate_counter;
  struct Gate gates[GATES_MAX];
};

void
context_init (struct Context * context)
{
  memset (context, 0, sizeof (*context));
  context->wire_counter = 0;
}

void
context_add_gate (struct Context * context, uint8_t wire_in1, uint8_t wire_in2, uint8_t wire_out, enum gate_type gate_type)
{
  if (context->gate_counter >= GATES_MAX)
    {
      return;
    }
  else
    {
      struct Gate *gate = &context->gates[context->gate_counter++];
      gate->gate_type = gate_type;
      gate->wire_in1 = wire_in1;
      gate->wire_in2 = wire_in2;
      gate->wire_out = wire_out;
    }
}

uint8_t
auto_create_wire (struct Context * context, uint8_t value)
{
  uint8_t wire_index = context->wire_counter;
  context->wires_in[wire_index] = value;
  context->wires_out[wire_index] = value;
  uint8_t result = wire_index;
  ++context->wire_counter;
  return result;
}

void
tick (struct Context * context)
{
  for (uint8_t i = 0; i < context->gate_counter; i++)
    {
      switch (context->gates[i].gate_type)
        {
        case GATE_AND:
          context->wires_in[context->gates[i].wire_out]
              = context->wires_in[context->gates[i].wire_in1]
                & context->wires_in[context->gates[i].wire_in2];
          break;
        case GATE_OR:
          context->wires_in[context->gates[i].wire_out]
              = context->wires_in[context->gates[i].wire_in1]
                || context->wires_in[context->gates[i].wire_in2];
          break;
        case GATE_NOT:
          context->wires_in[context->gates[i].wire_out]
              = !(context->wires_in[context->gates[i].wire_in1]);
          break;
        case GATE_XOR:
          context->wires_in[context->gates[i].wire_out]
              = context->wires_in[context->gates[i].wire_in1]
                ^ context->wires_in[context->gates[i].wire_in2];
          break;
        default:
          return;
        }
    }
}

/*
  Test tasks are below
*/

int
main (int argc, char * argv[])
{
  struct Context init_context;
  context_init (&init_context);
  uint8_t w_a = auto_create_wire (&init_context, 1);
  uint8_t w_b = auto_create_wire (&init_context, 0);
  uint8_t w_notb = auto_create_wire (&init_context, 0);
  uint8_t w_out = auto_create_wire (&init_context, 0);
  context_add_gate (&init_context, w_b, 0, w_notb, GATE_NOT);
  context_add_gate (&init_context, w_a, w_notb, w_out, GATE_AND);
  tick (&init_context);
  tick (&init_context);
  printf("%d\n", init_context.wires_in[w_out]);
  return 0;
}
