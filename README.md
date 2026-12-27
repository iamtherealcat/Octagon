# Octagon

![Octagon loader interface on Windows](docs/preview.jpg)

An animated octagonal tunnel fills the sign-in screen. Octagon is a standalone Dear ImGui interface with a registration form, six game cards, a video player and animated language switching.

## Try it

- Select **Register** to switch forms or **Login** to open the library.
- Pick a highlighted card to view its details. In the player, **Space** pauses or resumes playback and **F** toggles the large view.
- Open the gear to switch the settings between English and Russian. **Esc** takes you back one screen.
- **Insert** hides or restores the interface. **Alt+F4** closes it.

Use fictional input only. Sign-in and launch actions are simulated locally. The interface runs offline and does not connect to games or change other processes.

## Build on Windows

Install **Visual Studio 2026** with **Desktop development with C++**, the x64 MSVC toolchain and a Windows SDK. Open [Octagon.sln](Octagon.sln), select **Release | x64** and press **Ctrl+F5**.

Keep the [data folder](framework/data) with the source. The build embeds its fonts, shaders and other resources in `bin/Release/Octagon.exe` so the executable can run on its own.

From PowerShell, run `.\build.ps1 -Test` in the repository root to build and run four offline tests of 3,000 frames each.

## Inside the project

- [Interface](framework/gui.cpp), [headers](framework/headers) and [widgets](framework/widgets) contain the screen logic and controls.
- The [tunnel shader](framework/data/shaders/surface.hlsl) draws the animated background. The [catalog](framework/settings/catalog.hpp) provides the sample cards.
- The [product view](framework/helpers/product.cpp) and [player](framework/helpers/review.cpp) handle preview playback. Both silent clips are custom renders.
- [Entry point](framework/main.cpp), [Win32 host](framework/helpers/host.cpp) and [DirectX 11 renderer](framework/helpers/gpu.cpp) run the application.
- [Visual Studio project](framework/Octagon.vcxproj) uses [Project.props](framework/settings/Project.props) for the build paths. [Playback scripts](framework/tests) exercise the UI.

## Credits

Code Engine recreated the interface shown in [Ostin’s Untouchable showcase](https://www.youtube.com/watch?v=-kbkFBKzA8Q). Third-party artwork and trademarks belong to their respective owners. This project grants no redistribution rights for third-party artwork.

[Dear ImGui](thirdparty/imgui/LICENSE.txt) uses the MIT license. [Inter](framework/data/fonts/Inter-OFL.txt) uses the SIL Open Font License.
