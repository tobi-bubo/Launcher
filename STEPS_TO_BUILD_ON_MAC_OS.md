# 1. Install dependencies
brew install qt@5 cmake
# Java 8 builds the launcher; 1.20.5+ uses Java 21, and 26.4.1 needs Java 25.
brew install --cask temurin@8 temurin@21 temurin@25

# 2. Ensure submodules are initialized
cd /Users/tobiaschrebet/Launcher
git submodule update --init --recursive

# 3. Configure in build directory
mkdir -p /Users/tobiaschrebet/Launcher/build
cd /Users/tobiaschrebet/Launcher/build

JAVA_HOME=$(/usr/libexec/java_home -v 1.8) cmake \
 -DCMAKE_C_COMPILER=/usr/bin/clang \
 -DCMAKE_CXX_COMPILER=/usr/bin/clang++ \
 -DCMAKE_BUILD_TYPE=Release \
 -DLauncher_NOTIFICATION_URL:STRING=https://files.multimc.org/notifications.json \
 -DCMAKE_INSTALL_PREFIX:PATH="/Users/tobiaschrebet/Launcher/dist" \
 -DCMAKE_PREFIX_PATH="$(brew --prefix qt@5)" \
 -DQt5_DIR="$(brew --prefix qt@5)/lib/cmake/Qt5" \
 -DLauncher_UPDATER_BASE=https://files.multimc.org/update/ \
 -DLauncher_PASTE_EE_API_KEY:STRING=utLvciUouSURFzfjPxLBf5W4ISsUX4pwBDF7N1AfZ \
 -DLauncher_ANALYTICS_ID:STRING=UA-87731965-2 \
 -DLauncher_LAYOUT=mac-bundle \
 -DLauncher_BUILD_PLATFORM=osx64-5.15.2 \
 -DLauncher_BUG_TRACKER_URL=https://github.com/UltimMC/Launcher/issues \
 -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 \
 -DLauncher_EMBED_SECRETS=On \
 -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
 /Users/tobiaschrebet/Launcher

# 4. Build, test, and install to /Users/tobiaschrebet/Launcher/dist
make -j$(sysctl -n hw.logicalcpu)
make test
cmake -E remove_directory "/Users/tobiaschrebet/Launcher/dist"
make install
chmod +x "/Users/tobiaschrebet/Launcher/dist/UltimMC.app/Contents/MacOS/UltimMC"

## Rebuild after changing source files

cd /Users/tobiaschrebet/Launcher
JAVA_HOME=$(/usr/libexec/java_home -v 1.8) cmake -S . -B build
cmake --build build --parallel "$(sysctl -n hw.logicalcpu)"
ctest --test-dir build --output-on-failure
cmake -E remove_directory dist
cmake --install build
chmod +x "dist/UltimMC.app/Contents/MacOS/UltimMC"


## Copy to Applications

Quit UltimMC before replacing its code.

# Replace only the app code; keep Data to preserve instances and settings.
mkdir -p /Applications/UltimMC.app
cmake -E remove_directory /Applications/UltimMC.app/Contents
ditto /Users/tobiaschrebet/Launcher/dist/UltimMC.app/Contents /Applications/UltimMC.app/Contents
chmod -R u+w /Applications/UltimMC.app
xattr -cr /Applications/UltimMC.app
# 1. Sign all standalone .dylib files and Qt plugins
find /Applications/UltimMC.app/Contents/MacOS /Applications/UltimMC.app/Contents/PlugIns -type f -name "*.dylib" -exec codesign --force --sign - {} \;

# 2. Sign the Qt framework binaries changed by bundle fixups, then each framework bundle
find /Applications/UltimMC.app/Contents/Frameworks -type f -path "*/Versions/*/*" -exec codesign --force --sign - {} \;
find /Applications/UltimMC.app/Contents/Frameworks -maxdepth 1 -name "*.framework" -exec codesign --force --sign - {} \;

# 3. Verify the Cocoa plugin and QtCore framework signatures
codesign --verify --strict --verbose=2 /Applications/UltimMC.app/Contents/PlugIns/platforms/libqcocoa.dylib
codesign --verify --ignore-resources --strict --verbose=2 /Applications/UltimMC.app/Contents/Frameworks/QtCore.framework/Versions/5/QtCore

# 4. Launch the app
open /Applications/UltimMC.app

# In UltimMC, open the instance settings > Java > Auto-detect and select Java 25 for 26.4.1.
# Use Java 21 for versions such as 1.21.
