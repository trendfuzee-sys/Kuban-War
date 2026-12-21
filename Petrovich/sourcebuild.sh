#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
cat Assets/base.xz.* | xz -dc > base
echo "a2e67625cec48eb0fc10ccc63d8cee06cb561634183eafd336f0a7e37702dbec  base" | sha256sum -c -
(cd Petrovich06 && python3 vehicle.py)
python3 homes.py
python3 nature.py
python3 font.py
python3 weather.py
python3 atelier.py
(cd Textures && g++ -O3 -std=c++17 -fopenmp finish.cpp -o finish && OMP_NUM_THREADS=2 ./finish)
python3 Music/compose.py
python3 import17.py
python3 import18.py
python3 import22.py
python3 import23.py
python3 import25.py
python3 import26.py
python3 import27.py
python3 import29.py
python3 import30.py
python3 recordings20.py
python3 pack.py
python3 build.py
