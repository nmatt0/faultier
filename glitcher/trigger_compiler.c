#include "trigger_compiler.h"

#include "hardware/pio.h"
#include "hardware/pio_instructions.h"

void trigger_high(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_pin(1, 0);
    ft_pio_program_add_inst(program, inst);
}

void trigger_low(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_pin(0, 0);
    ft_pio_program_add_inst(program, inst);
}

void trigger_rising(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_pin(0, 0);
    ft_pio_program_add_inst(program, inst);
    inst = pio_encode_wait_pin(1, 0);
    ft_pio_program_add_inst(program, inst);
}

void trigger_falling(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_pin(1, 0);
    ft_pio_program_add_inst(program, inst);
    inst = pio_encode_wait_pin(0, 0);
    ft_pio_program_add_inst(program, inst);
}

void trigger_pulse_positive(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_pin(0, 0);
    ft_pio_program_add_inst(program, inst);
    inst = pio_encode_wait_pin(1, 0);
    ft_pio_program_add_inst(program, inst);
    inst = pio_encode_wait_pin(0, 0);
    ft_pio_program_add_inst(program, inst);
}

void trigger_pulse_negative(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_pin(1, 0);
    ft_pio_program_add_inst(program, inst);
    inst = pio_encode_wait_pin(0, 0);
    ft_pio_program_add_inst(program, inst);
    inst = pio_encode_wait_pin(1, 0);
    ft_pio_program_add_inst(program, inst);
}

// UART trigger: block the glitch SM on PIO IRQ flag 4 instead of an input pin.
// The CPU (main.c trigger-wait loop) matches the configured byte pattern on the
// aux UART (uart1) and force-sets IRQ 4 to release the SM. WAIT 1 IRQ 4 clears
// the flag when satisfied, so it re-arms cleanly for the next shot.
void trigger_uart(struct ft_pio_program *program) {
    uint inst = pio_encode_wait_irq(1, false, 4);
    ft_pio_program_add_inst(program, inst);
}
