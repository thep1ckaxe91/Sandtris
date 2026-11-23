from conan import ConanFile
from conan.tools.cmake import CMakeDeps, CMakeToolchain, cmake_layout


class SandtrisConan(ConanFile):
    name: str = "Sandtris"
    version: str = "1.0"
    settings: tuple[str, ...] = ("os", "compiler", "build_type", "arch")

    requires: list[str] = [
        "protobuf/6.32.1",
        "gtest/1.17.0",
        "sdl/2.32.10",
        "sdl_ttf/2.24.0",
        "sdl_image/2.8.8",
        "sdl_mixer/2.8.1",
        "libsdlgame/0.1.0",
    ]

    default_options: dict[str, bool] = {
        "sdl/*:wayland": False,
        "sdl/*:pulse": True,
        "pulseaudio/*:shared": True,
    }

    def layout(self) -> None:
        cmake_layout(self)

    def generate(self) -> None:
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.generate()

    def build_requirements(self) -> None:
        self.tool_requires("m4/1.4.19")
