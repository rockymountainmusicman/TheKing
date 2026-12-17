# Circuit notes

Source: a published schematic (not included here). Two identical channels (IN.1/OUT.1 and IN.2/OUT.2) built around two JRC4580D dual op-amps. Rail is 9 V, bias VB = 4.5 V.

## Per-channel signal path

| Stage | Parts | Model (`Source/dsp/KingCircuit.h`) |
|---|---|---|
| Input | C1 10n, R1 1M to GND, R2 1M to VB | 1st-order high-pass, ~32 Hz |
| Gain stage (IC1A, non-inverting) | GAIN 100kB, C2 100p, R3 10k, R5 27k, R4 33k, C4/C3 10n | `gainStageCoeffs()` biquad, H = 1 + Zf/Zg |
| Coupling | C5 100n, R6 10k | 1st-order high-pass |
| Fixed-gain stage (IC1B) | R7 220k / R8 6.8k, i.e. gain ~33x | static gain + soft rail limit |
| Clipper | R9 1k, DIP switch, D1-D4 (2 in series each way), D5/D6 (1 each way) | `DiodeClipper`: Newton solve of the diode equation |
| Tone / presence | TONE 25kB, PRES 50k, R10 6k8, C6 10n, C7 10n | `toneCoeffs()` biquad |
| Volume | VOL 100kA | audio taper (knob squared) |
| Output | C9 1uF, R11 1M | 1st-order high-pass |

The clipping DIP switch is exposed as a 4-way choice: Off, Soft (1 diode each way), Hard (2 diodes in series each way) and Asymmetric (1 diode one way, 2 the other). The asymmetric mode is a design choice, not read from the schematic: parallel diode sets just clip at the lower voltage, so that mode sounded the same as Soft.

The right-hand block (R12, D7, C10, C11, LEDs, SW1/SW2) is power supply filtering, reverse protection and status LEDs. It is not modelled.

## Assumptions to verify

This model was derived from reading a low-resolution schematic image. Please check these against the original:

1. Exact pot wiring (which lug is wiper, direction of the tone/presence network).
2. Whether the DIP switch bypasses or selects diode branches.
3. The tone/presence network is modelled unloaded, with no interaction with the volume pot.
4. Op-amp output swing is approximated as +/-3.6 V with a tanh limiter. The real JRC4580 is more abrupt.
5. Diode parameters are SPICE defaults for a 1N4148; change them in `parts::` if you use other diodes.

## Next steps

- Compare against an LTspice/ngspice simulation of the netlist and tune the model.
- Replace the biquads with a wave-digital or state-space model if you want pot interaction.
- Add presets and a proper GUI.
