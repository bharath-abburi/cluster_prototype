# cluster_prototype

An Automotive Instrument Cluster Application developed in modern C++ that simulates a real vehicle dashboard system with:

- Digital instrument cluster (RHMI)
- Warning alerts
- Vehicle telltales
- CAN message processing
- Real-time vehicle data monitoring

The project mimics the software architecture used in modern automotive ECUs and digital cockpit systems.

## Project Structure

```
cluster_prototype/
├── CMakeLists.txt              # Root build configuration
├── include/                    # Public headers
│   └── cluster_prototype/
│       └── common.h
├── src/                        # C++ source code
│   ├── main.cpp
│   ├── can/                    # CAN bus module
│   ├── vehicle/                # Vehicle data module
│   └── cluster/                # Instrument cluster module
├── frontend/                   # Separate frontend (HTML/CSS/JS)
│   ├── index.html
│   ├── css/
│   ├── js/
│   └── assets/
└── build/                      # Build output (gitignored)
```

## Building (C++ Backend)

```bash
cmake -B build -S .
cmake --build build
```

## Running

```bash
./build/cluster_prototype
```

## Frontend

Open `frontend/index.html` in a browser to see the dashboard UI simulation.
