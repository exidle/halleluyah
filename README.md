
# Halleluyah

Halleluyah is answering the question of what is the meaning of life...
Actually it proves Bias formula for a probability distribution, - how many times one have to throw n dice to get on on upper side of them one.

## Usage 
```sh
hallelluyah -n <number of dice> -j <number of threads>
    ```
## Build

Make sure you have installed [conan](https://conan.io/)
As well you need to have installed [CMake](https://cmake.org/) and compiler with C++20 support

Then to build you need to run:
```sh
conan install . -b=build --build=missing
conan build .
```
