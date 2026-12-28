Smart UPS & Pure/Square-Wave Inverter with Dynamic Load Shedding

A 12V DC to 220V AC inverter and uninterruptible power supply (UPS) featuring real-time battery protection, critical/non-critical load division, and switching transient suppression.

System Architecture

• Inverter Stage: Push-pull topology driven by CD4047 / EGS002 architectures with IR2110 gate drivers and IRF540N power MOSFETs stepping up through a 12-0-12V center-tapped transformer.
• Supervisory Controller: Arduino-based monitoring system tracking 12V lead-acid battery voltage and load current in real time.
• Dynamic Load Shedding: Automatically disconnects non-critical AC load buses via relays during low-battery or overload conditions while keeping critical loads powered.

Key Engineering Challenges Solved

• Inductive Kickback & Ringing: Mitigated high-voltage no-load spikes (400V+) across the secondary winding by sizing and installing a non-polarized AC metal-film snubber/filter capacitor.
• Gate Drive Stability: Resolved asymmetric gate voltages and driver latch-up using local decoupling capacitors and proper ground referencing.

Hardware & Tools Used

• Components: Arduino, IR2110, CD4047 / EGS002, IRF540N MOSFETs, 12-0-12V 5A Transformer, Relay Module
• Simulation: MATLAB / Simulink (SPST/SPDT changeover logic)
