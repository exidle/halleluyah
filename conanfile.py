
from conan import ConanFile
from conan.tools.cmake import CMake, CMakeDeps, cmake_layout


class Halleluyah(ConanFile):
    name = "halelluya"
    version = "0.1"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain"

    def generate(self):
        deps = CMakeDeps(self)
        deps.check_components_exist = True
        deps.generate()

    def requirements(self):
        self.requires("argparse/3.2")

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def layout(self):
        cmake_layout(self)
