# Seeded defect catalogue

The project is intentionally flawed. This catalogue is for the demo operator; keep it
separate from the source tree when presenting a blind static-analysis exercise.

| ID | File | Seeded issue | Likely analysis/test angle |
|---|---|---|---|
| D01 | `src/sensor_manager.c` | Output pointer dereferenced without NULL check | Null dereference |
| D02 | `src/data_processing.c` | `values` dereferenced without NULL validation when count > 0 | Null dereference |
| D03 | `src/data_processing.c` | Pressure upper bound missing | Incorrect validation / boundary condition |
| D04 | `src/data_processing.c` | kPa-to-bar conversion uses factor 10 instead of 100 | Logic defect caught by unit test |
| D05 | `src/protocol_parser.c` | Payload length not checked against input length | Buffer over-read |
| D06 | `src/protocol_parser.c` | Payload length not checked against packet capacity | Buffer overflow |
| D07 | `src/protocol_parser.c` | Encode API does not validate pointers or max payload | Null dereference / bounds |
| D08 | `src/configuration.c` | Unbounded `strcpy` | Buffer overflow risk |
| D09 | `src/configuration.c` | Zero sample period and unsupported sensor bits accepted | Missing validation |
| D10 | `src/data_logger.c` | Circular-buffer head does not wrap | Out-of-bounds write |
| D11 | `src/data_logger.c` | Logger read indexing ignores ring-buffer position | Incorrect data retrieval |
| D12 | `src/device_state.c` | No legal state-transition validation | State-machine logic defect |
| D13 | `src/checksum.c` | NULL data pointer not checked for nonzero length | Null dereference |
| D14 | `src/diagnostics.c` | Global state is not synchronized | Potential race if called concurrently |

## Demo safety

Do not run malformed-packet, null-pointer, or logger-overflow scenarios against a
production process. For a live demo, use static analysis first, then execute the supplied
unit tests. They check expected behavior without intentionally forcing the most severe
memory-corruption paths. Additional negative tests should be run only in an isolated process.
