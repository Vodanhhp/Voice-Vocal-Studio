VOICE VOCAL STUDIO - DONG GOI BO CAI

1. Dieu kien
- Da build ung dung cau hinh Release / x64 trong Visual Studio.
- Da cai Inno Setup 6.
- File HUONG_DAN_SU_DUNG.txt nam o thu muc goc repository.

2. Chuan bi file EXE
Mo PowerShell tai thu muc Installer va chay:
  .\\PreparePayload.ps1

Neu file EXE nam o vi tri khac:
  .\\PreparePayload.ps1 -ExePath "D:\\duong-dan\\VoiceVocalStudio.exe"

Script se copy EXE vao Installer\\Payload\\VoiceVocalStudio.exe.

3. VB-CABLE tuy chon
- Khong tu dong tai hoac dong goi driver tu ben thu ba.
- Chi khi da xac minh quyen phan phoi va co bo cai x64 chinh thuc, dat file:
  Installer\\Drivers\\VBCABLE_Setup_x64.exe
- Neu file nay co mat luc Compile, bo cai se hien tuy chon cai VB-CABLE.
- Neu may da co VB-Audio/VB-CABLE trong danh sach go bo cai Windows, trinh cai dat se bo qua.
- Neu khong co file driver, bo cai van tao duoc va khong hien tuy chon VB-CABLE.

4. Tao bo cai
- Mo Installer\\VoiceVocalStudio.iss bang Inno Setup Compiler.
- Bam Compile.
- File dau ra:
  Installer\\Output\\VoiceVocalStudio_Setup.exe

5. Hanh vi bo cai
- Cai ung dung vao Program Files.
- Tao shortcut Start Menu va tuy chon shortcut Desktop.
- Tao uninstaller.
- Chep HUONG_DAN_SU_DUNG.txt vao thu muc cai dat.
- Cuoi qua trinh cai dat, hien tuy chon mo huong dan (mac dinh duoc chon).

Luu y:
- Chua ky so bo cai. Windows SmartScreen co the hien canh bao voi bo cai chua co chu ky so.
- Can kiem tra tren may Windows 10/11 sach truoc khi phat hanh.
- Bo cai hien tai la x64.
