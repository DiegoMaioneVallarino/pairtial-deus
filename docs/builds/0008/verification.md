# Verification
Linux Debug, Release, Clang ASan+UBSan: 40/40 each. See logs for actual configure/build/test commands and output. Pipeline prints 16 with six nodes; regression checks changed parameter gives 20. Demand test skips unrelated incomplete branch. Tests cover missing inputs, registry errors, output type validation and callback exceptions. No independent review or remote CI.
