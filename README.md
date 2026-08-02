To run:
mkdir build
cd build
cmake -G "Visual Studio 18 2026" ..
cmake --build . --config Debug --target simulacion-final1

To test:
cmake --cmake --build . --config Debug runUnitTest
