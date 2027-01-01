clear
cat << "INFO"
║Installer╠═══════════════════════════════════
Program                  WebBrowser
Developer                ©Sakuragi_Dev
Installer Versionv       10.2
WebBrowser Version       30.6
══════════════════════════════════════════════
[1] Install Dependencies
[2] Install Application
[3] Uninstall Application
[*] Exit Installer
==============================================
*Select ID to Execute Action
INFO
ER(){
pkg update && pkg upgrade &&
pkg install x11-repo gtk3 webkit2gtk-4.1 pulseaudio gstreamer gst-plugins-base gst-plugins-good gst-libav clang make cmake pkg-config -y
read -p "Press Enter to return"
exit 0
}
EH(){
clang++ $(dirname "$0")/assets/WebBrowser.cpp -o $(dirname "$0")/assets/WebBrowser $(pkg-config --cflags --libs gtk+-3.0 webkit2gtk-4.1) -std=c++17 -Wno-deprecated-declarations
mkdir -p $PREFIX/share/WebBrowser
mkdir -p $PREFIX/share/icons/hicolor/64x64/apps/
mkdir -p $PREFIX/share/applications/
mkdir -p $HOME/Desktop/
cp $(dirname "$0")/res/WebBrowser.png $PREFIX/share/icons/hicolor/64x64/apps/
cp $(dirname "$0")/assets/WebBrowser.desktop $PREFIX/share/applications/
cp $(dirname "$0")/assets/WebBrowser $PREFIX/bin/
chmod +x $PREFIX/share/applications/WebBrowser.desktop
chmod +x $PREFIX/bin/WebBrowser
read -p "Press Enter to return"
exit 0
}
EM(){
rm -rf $PREFIX/share/WebBrowser
rm -rf $PREFIX/share/icons/hicolor/64x64/apps/WebBrowser.png
rm -rf $PREFIX/share/applications/Rearend_WebBrowser.desktop
rm -rf $PREFIX/bin/WebBrowser
rm -rf $HOME/.config/WebBrowser/
apt autoremove
pkg clean
read -p "Press Enter to return"
exit 0
}
cd $(dirname "$0")
while true; do
  read -s -n1 key
    case $key in
       1) clear && ER ;;
       2) clear && EH ;;
       3) clear && EM ;;
       *) exit 0 ;;
    esac
  done