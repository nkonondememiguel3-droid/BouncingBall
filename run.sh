
#!/bin/bash

cmake -B build -S .
cd build && make && cd ..

./build/hello-world

