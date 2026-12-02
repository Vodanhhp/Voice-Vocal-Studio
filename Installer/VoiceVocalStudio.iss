#define MyAppName "Voice Vocal Studio"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Tuấn Lương"
#define MyAppExeName "VoiceVocalStudio.exe"
#define PayloadDir "Payload"
#define DriverFile AddBackslash("Drivers") + "VBCABLE_Setup_x64.exe"

#if !FileExists(AddBackslash(PayloadDir) + MyAppExeName)
  #error "Khong tim thay Installer/Payload/VoiceVocalStudio.exe. Hay build Release va chay PreparePayload.ps1 truoc."
#endif

[Setup]
AppId={{B81D5D0D-5A4A-4E48-8E4A-5B77D3B6A911}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\Voice Vocal Studio
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
UninstallDisplayIcon={app}\{#MyAppExeName}
OutputDir=Output
OutputBaseFilename=VoiceVocalStudio_Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
MinVersion=10.0
SetupLogging=yes
CloseApplications=yes
RestartApplications=no
ShowLanguageDialog=no

[Languages]
Name: "vietnamese"; MessagesFile: "compiler:Languages\Vietnamese.isl"

[Tasks]
Name: "desktopicon"; Description: "Tạo biểu tượng trên Desktop"; GroupDescription: "Lối tắt:"; Flags: checkedonce
#if FileExists(DriverFile)
Name: "installvbcable"; Description: "Cài thêm VB-CABLE (chỉ chọn nếu bạn cần gửi âm thanh sang ứng dụng livestream/ghi âm)"; GroupDescription: "Thành phần tùy chọn:"; Flags: unchecked; Check: not IsVBCableInstalled
#endif

[Files]
Source: "{#PayloadDir}\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\HUONG_DAN_SU_DUNG.txt"; DestDir: "{app}"; Flags: ignoreversion
#if FileExists(DriverFile)
Source: "{#DriverFile}"; DestDir: "{tmp}"; Flags: deleteafterinstall
#endif

[Icons]
Name: "{group}\Voice Vocal Studio"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\Voice Vocal Studio"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
#if FileExists(DriverFile)
Filename: "{tmp}\VBCABLE_Setup_x64.exe"; Description: "Chạy trình cài đặt VB-CABLE"; StatusMsg: "Đang mở trình cài đặt VB-CABLE..."; Flags: waituntilterminated; Tasks: installvbcable; Check: not IsVBCableInstalled
#endif
Filename: "{app}\HUONG_DAN_SU_DUNG.txt"; Description: "Mở hướng dẫn sử dụng Voice Vocal Studio"; Flags: postinstall shellexec

[Code]
function IsVBCableInstalled: Boolean;
var
  Names: TArrayOfString;
  I: Integer;
  DisplayName: string;
  BaseKey: string;
begin
  Result := False;
  BaseKey := 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall';

  if RegGetSubkeyNames(HKLM64, BaseKey, Names) then
    for I := 0 to GetArrayLength(Names) - 1 do
      if RegQueryStringValue(HKLM64, BaseKey + '\' + Names[I], 'DisplayName', DisplayName) then
        if (Pos('VB-AUDIO', Uppercase(DisplayName)) > 0) or
           (Pos('VB-CABLE', Uppercase(DisplayName)) > 0) then
        begin
          Result := True;
          Exit;
        end;

  if RegGetSubkeyNames(HKLM32, BaseKey, Names) then
    for I := 0 to GetArrayLength(Names) - 1 do
      if RegQueryStringValue(HKLM32, BaseKey + '\' + Names[I], 'DisplayName', DisplayName) then
        if (Pos('VB-AUDIO', Uppercase(DisplayName)) > 0) or
           (Pos('VB-CABLE', Uppercase(DisplayName)) > 0) then
        begin
          Result := True;
          Exit;
        end;
end;
