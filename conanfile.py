from conan import ConanFile
from conan.errors import ConanInvalidConfiguration
from conan.tools.cmake import cmake_layout


class GrainConan(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"
    default_options = {
        "*:fPIC": True,
        "*:shared": False,
        "libraw/*:with_jpeg": "libjpeg-turbo",
        "jasper/*:with_libjpeg": "libjpeg-turbo",
    }

    def requirements(self):
        self.requires("fmt/10.2.1")
        self.requires("spdlog/1.14.1")
        self.requires("stduuid/1.2.3")
        self.requires("nlohmann_json/3.12.0")
        self.requires("libraw/0.22.3")
        self.requires("libjpeg-turbo/3.2.0")
        self.requires("p-ranav-glob/0.0.1")
        self.requires("yaml-cpp/0.9.0")

    def validate(self):
        if self.settings.os not in ("Macos", "Linux"):
            raise ConanInvalidConfiguration(
                "Grain currently supports only macOS and Linux."
            )

    def layout(self):
        cmake_layout(self)
