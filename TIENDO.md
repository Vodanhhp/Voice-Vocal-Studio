# TIẾN ĐỘ VOICE VOCAL STUDIO

**Cập nhật:** 27/11/2026  
**Trạng thái:** Môi trường JUCE/Visual Studio đã build và chạy thành công; đang hoàn thiện giao diện điều khiển trước khi triển khai audio engine.

## 1. Môi trường đã kiểm tra
- Windows trên máy Dell OptiPlex 5040.
- JUCE đã được đặt tại `E:\\JUCE`; thư viện module tại `E:\\JUCE\\modules`.
- Repository local: `E:\\Voice-Vocal-Studio`.
- Projucer mở được `VoiceVocalStudio.jucer`.
- Đã cấu hình đường dẫn module JUCE và lưu project.
- Visual Studio 2026: Rebuild Solution thành công.
- Ứng dụng chạy được bằng Ctrl+F5.

## 2. Giao diện hiện tại
Bản giao diện studio đang được dựng với:
- Nền tối, tiêu đề và trạng thái Audio Engine.
- Khu vực chọn thiết bị đầu vào/đầu ra (hiện mới là khung giao diện, chưa liệt kê thiết bị thật).
- Mixer: Input Gain, Mic Volume, Output.
- EQ: Bass, Mid, Treble.
- Compressor: Threshold, Ratio, Attack, Release.
- Làm sạch/màu giọng: De-esser, Saturation, Noise Reduction, Limiter.
- Preset lựa chọn: Karaoke, MC/Trò chuyện, Podcast, Livestream.
- Công tắc bật/tắt nhóm, nút xử lý tổng và Bypass.
- Khu vực hiển thị trạng thái mức tín hiệu.

**Giới hạn cần nhớ:** Đây là UI prototype. Các núm vặn có thể thay đổi giá trị trên giao diện nhưng chưa nối với DSP; công tắc/preset chưa thay đổi âm thanh; meter chưa lấy tín hiệu thật. Không được coi là xử lý giọng hát đã hoạt động.

## 3. Định hướng sản phẩm đã thống nhất
- Ứng dụng Windows xử lý giọng nói/giọng hát realtime, phục vụ karaoke online, MC, trò chuyện và livestream.
- Chất giọng hướng tới: nam ấm, dày, tự nhiên, rõ và truyền cảm.
- Không mặc định loại bỏ Echo/Reverb từ vang số hoặc sound card nếu hiệu ứng đó đang nghe hay.
- Tách đường người hát nghe trực tiếp và đường âm thanh xử lý gửi lên ứng dụng online.
- Chế độ mặc định ưu tiên hát đúng nhịp: người hát nghe qua Direct Monitoring của thiết bị ngoài; máy tính xử lý đường gửi online.
- Chế độ nghe tiếng đã xử lý qua PC chỉ bật khi độ trễ thực tế đủ thấp và có cảnh báo.
- Không hứa trước độ trễ tổng thể dưới 10 ms; phải đo trên thiết bị thực tế.
- Không tự giả định người dùng đã có ASIO, VB-CABLE hoặc thiết bị micro ảo.

## 4. Sơ đồ tín hiệu dự kiến
Micro → Vang số (nếu có) → Mixer/Sound Card → Voice Vocal Studio → Virtual Microphone → ứng dụng online.

Đây là sơ đồ định hướng; cần xác nhận thiết bị thực tế trước khi cấu hình chi tiết.

## 5. Việc tiếp theo
- [ ] Đồng bộ giao diện mới về máy và kiểm tra build.
- [ ] Điều chỉnh bố cục/hiển thị sau khi chạy trên máy người dùng.
- [ ] Kết nối JUCE AudioDeviceManager để liệt kê và chọn thiết bị âm thanh thật.
- [ ] Hiển thị input/output meter theo tín hiệu thật.
- [ ] Xây dựng pipeline audio realtime.
- [ ] Kết nối từng núm/công tắc với tham số DSP thực.
- [ ] Thêm EQ, compressor, de-esser, limiter và saturation; kiểm tra từng khối bằng tín hiệu thật.
- [ ] Đánh giá noise reduction, latency, clipping và độ ổn định.
- [ ] Bổ sung lưu/tải preset và A/B sau khi pipeline DSP ổn định.

## 6. Nguyên tắc làm việc
- Hướng dẫn từng bước nhỏ; người dùng thao tác và báo kết quả rồi mới đi tiếp.
- Không yêu cầu chụp ảnh nếu có thể đọc tên mục hoặc thông báo trên màn hình.
- Không ghi nhận chức năng là hoàn thành nếu mới chỉ có giao diện.
- Không tự ý thay đổi cấu hình GitHub hoặc project local ngoài phạm vi đã thống nhất.
- Cập nhật file TIENDO.md sau mỗi phiên làm việc quan trọng.

## 7. Cap nhat 28/11/2026 - Preset

- Da ket noi ba preset co san voi cac tham so DSP: Giong nam am ap, Giong nam day, Karaoke nhac nhe.
- Chon preset se nap lai thong so cho cac nhom xu ly va bat cac nhom xu ly.
- Da them luu cau hinh tuy chinh ra tep `.vvpreset` trong thu muc du lieu nguoi dung.
- Da them mo va nap lai tep preset tuy chinh.
- Tep preset luu gia tri cac nut dieu khien, trang thai bat/tat tung nhom va am luong tong.
- Chua xac nhan build va kiem thu tren may nguoi dung; can Rebuild Solution va thu lan luot ba preset, luu tep, mo tep.

## 8. Cap nhat 28/11/2026 - Mo rong lua chon chat giong

- Mo rong danh sach preset tu 3 len 9 lua chon.
- Giu nguyen ba preset ban dau: Giong nam am ap, Giong nam day, Karaoke nhac nhe.
- Them cac lua chon: Giong muot ma, Giong sang ro, Giong tram am, Giong san khau, Giong truyen cam, Karaoke tu nhien.
- Moi lua chon nap dong bo cac thong so EQ, Compressor, De-Esser, Voice Enhance, Noise Gate, Tone Control va Reverb; dong thoi cap nhat cac nut dieu khien tren giao dien.
- Cac gia tri moi la diem khoi dau de thu nghiem, can nghe va hieu chinh tren micro/soundcard thuc te.
- Nguoi dung da Rebuild va kiem tra ca 9 preset; cac nut dieu khien cap nhat dong bo dung nhu mong doi.


## 9. Project checkpoint 28/11/2026 - Advanced vocal modules

### Confirmed product/UI direction
- The primary product goal is to improve singing voice quality and provide convincing, controllable voice-character changes.
- Advanced effects will be implemented as separate modules.
- Each module will have its own dedicated window or panel, opened only when the user clicks that module's button.
- Keep the main studio screen compact and uncluttered; do not place every advanced control on the main screen.
- Modules should be independently enableable/disableable and should cooperate safely in the realtime audio chain.
- Provide simple coordinated vocal modes/presets for ordinary users, while retaining deeper controls inside each module for advanced users.
- Preserve the existing working audio engine and DSP modules; add new processing as isolated modules rather than rewriting working code.
- Keep source/UI text ASCII-only for now to avoid encoding problems.

### Current implementation status
- Realtime JUCE audio device handling and the existing main studio UI are implemented.
- Input/output gain, monitor, processing and bypass routing are implemented.
- Five-band parametric EQ and its calculated response curve are implemented.
- Compressor, De-Esser, Voice Enhance, Noise Gate, Tone Control and Reverb DSP are implemented.
- Three original built-in presets and custom preset save/load are implemented.
- The built-in preset list has nine voice choices. The user has rebuilt and tested all nine; selecting each preset updates the corresponding controls as expected.
- The user has tested the earlier DSP blocks individually and confirmed audible operation for EQ, Compressor, Voice Enhance, Noise Gate, Tone Control and Reverb. De-Esser was accepted provisionally and may need further listening tests.- Nine-preset expansion is confirmed tested by the user on 28/11/2026.

### Planned advanced modules and implementation order
1. Pitch Correction / Auto-Tune:
   - Real-time pitch detection and correction with adjustable correction strength.
   - Provide key/scale selection; do not promise reliable musical correction without a suitable key/scale or other musical context.
   - Compare proven DSP implementations before choosing whether to build internally or add a dependency.
2. Vocal Leveling:
   - Improve vocal loudness consistency while preserving natural dynamics.
   - Review the current compressor before adding a separate rider/leveling stage.
3. Harmonic Saturation / Exciter:
   - Add controlled harmonics for warmth, density and presence without harsh clipping.
4. Pitch and Formant Shifter:
   - Support stylized lower/deeper and higher/feminine vocal characters.
   - Pitch and formant must be treated as separate controls; pitch alone does not create a convincing timbre change.
   - Evaluate sound quality and latency carefully; do not promise realistic identity conversion.
5. Vocal Doubler and Harmonizer:
   - Add vocal thickening/widening and harmony voices after the core pitch/formant path is stable.
6. Character Voice Effects:
   - Robot, Radio/Telephone and Alien/Character effects.
   - These are creative effects and can be scheduled after the core singing-quality modules.

### Engineering rules for new modules
- First inspect the current JUCE version, project configuration and existing audio callback before selecting libraries or changing dependencies.
- Keep realtime audio processing safe: avoid memory allocation, file I/O, blocking locks and expensive setup in the audio callback.
- Prepare buffers, filters and processing state outside the callback where possible.
- Test each module independently, then test combinations for CPU load, latency, clicks, dropouts and clipping.
- Prefer proven DSP libraries for difficult pitch/formant processing, but inspect license, compatibility, realtime suitability and maintenance before adding any dependency.
- Add one module at a time. Build and listen-test on the user's actual microphone and audio interface before moving to the next module.
- Do not redesign the main UI or alter existing working DSP without a specific reason and approval.

### Immediate next steps
- [ ] User pulls the latest main branch and builds/tests all nine built-in presets.
- [ ] Fetch and inspect the latest MainComponent.h, MainComponent.cpp and VoiceVocalStudio.jucer before any code changes.
- [ ] Confirm the JUCE version and current audio callback structure.
- [ ] Design a reusable module-window pattern and agree how module buttons open/close their dedicated controls.
- [ ] Evaluate pitch-correction DSP options and their latency/licensing before implementation.
- [ ] Implement and test the first advanced module as a separate, isolated unit.


### Implementation update 28/11/2026 - First module window scaffold
- Added a dedicated PITCH CORRECTION button to the main studio header.
- Clicking the button opens a separate, resizable Pitch Correction module window.
- Added the planned key, scale, correction amount and correction speed controls to establish the module layout.
- These controls are deliberately disabled and clearly marked as not connected to DSP yet; this is UI scaffolding only, not pitch correction processing.
- The module window is implemented as a separate content component so the same window pattern can be reused for future vocal modules.
- User build/test is pending.
- Next: user verifies the new window opens and closes correctly; then evaluate pitch-detection/correction DSP options and implement the audio processing separately.

### Implementation update 28/11/2026 - Pitch tracking stage
- Connected the Pitch Correction module controls to shared realtime parameters: song key, scale, correction amount and correction speed.
- Added a fixed-size, allocation-free monophonic pitch-analysis ring buffer and periodic normalized autocorrelation tracking in the audio callback.
- Added detected-note, nearest in-scale note and cents-offset readouts in the module window.
- Major, Natural Minor and Chromatic scale target selection are reflected in the analysis.
- Important: this is the pitch-detection and target-analysis stage only. It does not yet shift the audible signal or correct sung notes. Correction Amount and Speed are stored and ready for the next DSP stage; they are not yet audible controls.
- User must rebuild and test note tracking with a clean, single vocal/mic input. Polyphonic music, strong reverb, noise and very breathy/unvoiced sounds can confuse a monophonic pitch detector.
- Next: improve pitch tracking confidence/accuracy, then add a dedicated low-latency pitch-shifting engine before enabling audible correction.

### Implementation update 28/11/2026 - Experimental audible pitch correction

- Added a fixed-size dual-delay pitch shifter to the realtime audio path. The implementation uses two crossfaded delay taps with a moving read position to shift pitch without changing the playback rate.
- The shifter uses a preallocated 8192-sample buffer and performs no allocation or locking in the audio callback.
- Added an independent Pitch Correction ON/OFF toggle inside the Pitch Correction module. The main BAT XU LY control and Bypass still act as the overall processing master.
- Correction Amount now scales the measured cents offset toward the selected scale note.
- Correction Speed controls the smoothing time of the pitch-ratio changes.
- The pitch shift is limited to approximately plus/minus one semitone to reduce extreme artifacts.
- Delay taps move between approximately 3 ms and 18 ms. These are internal read delays, not a guaranteed end-to-end system latency measurement.
- The shifter continues to keep its delay buffer warm while disabled, then fades the processed signal in/out to reduce abrupt switching.
- This is an experimental dual-delay pitch shifter, not a formant-preserving PSOLA or phase-vocoder engine. It can produce chorus/granular artifacts, alter vocal formants, and sound unnatural on consonants, vibrato, noisy or polyphonic input.
- The source has been checked for ASCII-only text and the expected code paths have been verified by fetching the updated files from main.
- Build and listening tests have NOT yet been performed on the user's computer. Do not mark this module production-ready until the user rebuilds and tests it with a dry, single-voice microphone signal.
- Next test: compare OFF and ON at low Correction Amount first; then test stable sustained notes, note transitions, vibrato and the selected key/scale. Listen for pitch stability, metallic/chorus artifacts, clicks and latency.


### Cap nhat 28/11/2026 - Hang nut vocal va Vocal Leveling
- Giu nguyen 8 nhom xu ly chinh tren giao dien; khong di chuyen cac panel Dau vao/Dau ra, EQ, Compressor, De-Esser, Voice Enhance, Noise Gate, Tone Control va Reverb.
- Dua Pitch Correction xuong hang nut rieng o phia duoi, cung cac nut Vocal Leveling, Vocal Limiter, Warmth & Body, Vocal Clarity, Breath Control va Vocal Exciter.
- Moi nut mo mot cua so rieng. Warmth & Body, Vocal Clarity, Breath Control, Vocal Exciter va Vocal Limiter da co UI va DSP prototype. Vocal Limiter moi duoc cap nhat, chua build va chua nghe thu tren may dich.
- Them cua so Vocal Leveling voi cong tac ON/OFF, Target Level, Maximum Boost va Maximum Reduction.
- Them bo can bang muc am luong theo envelope, gioi han muc tang/cat, smoothing va nguong bao ve doan tin hieu nho de tranh nang tieng on khi hat ngat cau.
- Vocal Leveling chi chay khi BAT XU LY duoc bat, Bypass tat va cong tac Vocal Leveling ON. Khi tat module, gain rider tro ve unity theo smoothing.
- Xu ly realtime dung state co dinh, khong them cap phat bo nho hay khoa trong audio callback.
- Chua build hoac nghe thu tren may nguoi dung. Can Rebuild Solution va thu bang micro that; can kiem tra pumping, tieng on giua cau, do tu nhien va clipping.

## 10. Dinh huong dau ra am thanh ao - 28/11/2026

### Yeu cau da thong nhat
- Luong chinh: Microphone / sound card input -> Voice Vocal Studio DSP -> loa/tai nghe de monitor.
- Dong thoi can co duong gui chinh tin hieu da xu ly sang phan mem thu am.
- Dung virtual audio device (uu tien VB-CABLE) lam dau vao cho phan mem thu am.
- Muc tieu la phan mem thu am co the chon thiet bi ao lam recording input; khong tuyen bo rang moi phan mem tu dong nhan ma khong can chon thiet bi.

### Phan biet driver va EXE
- VB-CABLE la driver cap he thong Windows, phai cai rieng tren may dich; khong duoc dong goi hoac tu y cai driver vao bo cai Voice Vocal Studio.
- Voice Vocal Studio chi chon va mo endpoint audio da duoc Windows cai dat.
- Neu chi chon VB-CABLE lam output chinh thi am thanh se vao cable; can them mot duong monitor rieng de nguoi hat nghe qua loa/tai nghe dong thoi.

### Lo trinh ky thuat
1. Kiem tra va hoan thien viec liet ke/chon input va output endpoint trong Audio Settings.
2. Thiet ke hai dau ra dong thoi: virtual recording output va hardware monitor output. Khong duoc chi copy cung mot AudioIODevice neu driver/device khong ho tro; phai xu ly khac biet sample rate, channel count va buffer.3. Dung buffer co kich thuoc co dinh / co che thread-safe phu hop giua audio callback; khong cap phat bo nho, khong khoa trong callback realtime.
4. Them trang thai ro rang: chua cai VB-CABLE, da san sang, mat ket noi, hoac khong mo duoc endpoint.
5. Kiem thu tren may dich voi micro that, VB-CABLE, loa/tai nghe va it nhat mot phan mem thu am. Xac nhan file thu co EQ/DSP/Reverb va khong bi lap am, mat tieng, clipping hoac dropouts.

### Trang thai hien tai
- JUCE AudioDeviceSelectorComponent da ton tai trong cua so Cai dat thiet bi am thanh va co the chon audio device theo kha nang driver.
- Chua co duong xuat dong thoi rieng toi VB-CABLE va loa/tai nghe.
- Chua co phat hien / kiem tra VB-CABLE rieng, chua co UI trang thai virtual output.
- Chua duoc kiem thu voi VB-CABLE; chua the coi tinh nang thu am qua thiet bi ao la hoan thanh.
- Khong thay doi hoac dong goi driver ben thu ba trong giai doan nay.



### Implementation update 28/11/2026 - Warmth & Body module (DSP stage 1)
- Replaced the Warmth & Body placeholder window with a dedicated module window containing independent ON/OFF, Warmth and Body controls.
- Connected the controls to atomic realtime parameters consumed by the audio callback.
- Added a low-shelf stage centered around 145 Hz for controlled warmth and a peaking stage around 230 Hz for vocal body.
- Both controls use a neutral midpoint of 50%; their ranges are limited to approximately +/-4 dB and +/-3 dB respectively to reduce the risk of excessive bass buildup.
- The module is active only when the global processing chain is enabled, Bypass is off, and Warmth & Body is ON.
- Filter state is preallocated and processed in the existing audio callback; no new allocations or blocking locks were introduced there.
- This is an initial tonal-shaping implementation, not automatic room/mic correction. Listening tests are required to assess muddiness, proximity effect, microphone response and interaction with existing EQ/Voice Enhance/Tone controls.
- Build and listening tests on the user's computer are pending. Do not mark the module as confirmed working until the user rebuilds and tests with a real microphone.


### Implementation update 28/11/2026 - Vocal Clarity module (DSP stage 2)
- Replaced the Vocal Clarity placeholder with a dedicated module window containing independent ON/OFF, Clarity and Air controls.
- Connected both controls to atomic realtime parameters read by the audio callback.
- Clarity uses a moderate peaking EQ centered near 3.2 kHz to improve articulation and vocal presence.
- Air uses a high-shelf stage near 8.5 kHz for controlled upper-frequency openness.
- Both controls are neutral at 50%; their ranges are limited to approximately +/-3 dB to reduce harshness and sibilance.
- The module is active only when the global processing chain is enabled, Bypass is off, and Vocal Clarity is ON.
- Filter coefficients are updated outside the per-sample loop when control values change; filter state is preallocated and no new callback allocations or blocking locks were introduced.
- Build and listening tests on the user's computer are pending. Listen for intelligibility, harsh consonants, excessive S sounds and interaction with De-Esser, Voice Enhance and Tone Control.


### Implementation update 28/11/2026 - Breath Control module (DSP stage 3)
- Replaced the Breath Control placeholder window with a dedicated module window containing independent ON/OFF, Sensitivity and Breath Reduction controls.
- Connected the controls to atomic realtime parameters consumed by the audio callback.
- Added a fixed 5.5 kHz band-pass detector and a separate band signal path. The module estimates high-frequency breath energy and compares it with the overall vocal envelope before applying attenuation.
- Reduction is applied primarily to the detected high-frequency band rather than turning down the entire vocal signal, helping preserve the main voice.
- Added smoothed detector/envelope and gain behavior to reduce abrupt changes. The fixed filters are configured in prepareToPlay; no new allocations or blocking locks were added to the audio callback.
- The module runs only when global processing is enabled, Bypass is off, and Breath Control is ON.
- This is an initial breath-noise reduction stage, not a source-separation system. It may also affect quiet consonants, soft singing and vocal air; Sensitivity and Reduction need listening tests with the user's microphone.
- Build and listening tests on the user's computer are pending. Start with Sensitivity around 40-50% and Breath Reduction around 20-30%, then compare ON/OFF on breaths between phrases and quiet sung words.


### Implementation update 28/11/2026 - Vocal Exciter module (DSP stage 4)
- Replaced the Vocal Exciter placeholder with a dedicated window containing independent ON/OFF, Exciter Amount and Effect Mix controls.
- Added a fixed band-pass stage centered near 4.8 kHz to isolate upper vocal harmonics before nonlinear saturation.
- Added a bounded tanh waveshaping stage to generate controlled upper harmonics; Amount controls drive and Mix controls the added harmonic level.
- The wet contribution is smoothed over approximately 25 ms to reduce abrupt switching artifacts. The filter is configured in prepareToPlay and uses preallocated state; no new allocations or blocking locks were added to the audio callback.
- The module is active only when global processing is enabled, Bypass is off, and Vocal Exciter is ON.
- This is a subtle harmonic-excitation prototype, not a spectral enhancer or automatic de-esser. Excessive settings can emphasize hiss, S sounds and microphone noise; evaluate with the actual microphone and compare ON/OFF.
- Build and listening tests on the user's computer are pending. Start around Amount 20-30% and Effect Mix 15-25%, then raise gradually only if the vocal needs more brightness.


## 11. Trang thai cong viec - cap nhat sau khi nguoi dung thu Breath Control (28/11/2026)

### Da co phan xu ly DSP trong ma nguon
- Vocal Leveling: da co UI va DSP trong audio callback; can tiep tuc kiem tra thuc te neu chua co ket qua nghe thu day du.
- Warmth & Body: da co UI va DSP; nguoi dung da nghe thu bang micro tai nghe va bao am thanh co cai thien.
- Vocal Clarity: da co UI va DSP; nguoi dung xac nhan chuc nang hoat dong.
- Breath Control: da co UI va DSP; nguoi dung xac nhan module hoat dong va nghe thay mot so thay doi nhe. Hieu qua giam hoi tho chua duoc danh gia day du.
- Vocal Exciter: da viet UI va DSP prototype tren main, nhung chua build thanh cong va chua xac nhan hieu ung hoat dong tren may nguoi dung. Khong danh dau la module da hoat dong.
- Vocal Smooth: da them UI va DSP dynamic resonance control tren main; chua build va chua nghe thu tren may nguoi dung.

### Chua xac nhan sau khi trien khai
- Vocal Limiter: da co UI va DSP sample-peak limiter trong ma nguon; chua build va chua duoc nguoi dung nghe thu. Khong danh dau la hoat dong cho den khi nguoi dung xac nhan.
- Vocal Smooth: da co UI va DSP prototype; chua build va chua duoc nguoi dung nghe thu. Khong danh dau la hoat dong cho den khi nguoi dung xac nhan.

### Viec can lam tiep theo
1. Nguoi dung Pull main, Rebuild Solution va kiem tra Vocal Exciter bang micro that; so sanh ON/OFF, bat dau Amount 20-30%, Effect Mix 15-25%.
2. Rebuild va nghe thu Vocal Limiter tren may nguoi dung: bat/tat de so sanh cac doan hat nho va hat lon, kiem tra clipping, pumping va cam giac giong bi bop/nghet.
3. Kiem tra build va nghe thu tung module tren may dich. Chi danh dau hoan tat sau khi nguoi dung xac nhan.


### Implementation update 28/11/2026 - Vocal Limiter (DSP prototype)
- Replaced the Vocal Limiter placeholder with a dedicated module window and connected ON/OFF, Output Ceiling and Release Time controls to atomic parameters.
- Default settings: ceiling -1.0 dBFS and release 80 ms. UI ranges: ceiling -6.0 to -0.1 dBFS; release 20 to 300 ms.
- Added a final mono sample-peak gain limiter after the processing chain, Reverb and Master Volume, before duplicating the signal to output channels.
- Gain reduction is applied immediately when a sample exceeds the ceiling; gain recovery follows a smoothed exponential release. The gain state is initialized in prepareToPlay and no dynamic allocation or blocking lock was added to the audio callback.
- The module only limits while global processing is enabled, Bypass is off and Vocal Limiter is ON. When switched off, any existing gain reduction recovers smoothly toward unity.
- This is a sample-peak limiter without look-ahead or true-peak oversampling. It is an initial peak-control stage, not a guaranteed inter-sample true-peak ceiling or mastering brickwall limiter.
- Build and microphone listening tests on the user's computer are pending. Start at -1.0 dBFS / 80 ms; compare ON/OFF on loud syllables and watch for pumping, transient distortion or an unnaturally squeezed vocal.


### Implementation update 28/11/2026 - Vocal Smooth (dynamic resonance control prototype)
- Added a dedicated Vocal Smooth module window with ON/OFF, Sensitivity and Smoothing Intensity controls. Added its button to the existing bottom module row without changing the main panel groups.
- Added a pair of fixed band-pass filters centered near 3.4 kHz (Q 1.05): one for envelope detection and one for the signal band being attenuated.
- The detector uses smoothed attack/release envelope tracking. When the upper-mid resonance band rises above the sensitivity threshold, the module smoothly reduces only that band; the rest of the vocal signal remains in place.
- Default controls: Sensitivity 45%, Smoothing Intensity 35%. Intensity scales maximum reduction up to approximately 5.5 dB at 100%; the default setting is intentionally modest.
- Filters and state are initialized in prepareToPlay. Processing uses preallocated filter state and adds no dynamic allocation or blocking lock in the audio callback.
- Active only when global processing is enabled, Bypass is off and Vocal Smooth is ON. This is a single-band dynamic resonance-control prototype, not AI de-harshing or multi-band spectral processing. It may soften presence if overused and must be compared ON/OFF with the actual microphone.
- Build and listening tests on the user's computer are pending. Start at Sensitivity 40-50% and Intensity 25-35%; raise only if harshness is audible, and check that consonants and vocal clarity remain natural.


### Implementation update 28/11/2026 - Additional vocal presets
- Expanded the built-in preset list from 9 to 14 while preserving the original 9 presets.
- Added 5 starting profiles: MC nam tram, MC nu trung am, Nu cao sang, Nu thanh thoat and Nu tru tinh.
- Each new profile configures the existing 8 core processing groups: input/output gain, 5-band EQ, compressor, de-esser, voice enhance, noise gate, tone control and reverb.- The new values are conservative starting points, not studio-certified settings. Actual results depend on microphone, distance, voice range, room acoustics and external mixer processing. The user must audition and fine-tune each profile.
- The preset system currently applies the 8 core groups. Dedicated modules such as Vocal Leveling, Warmth & Body, Vocal Clarity, Breath Control, Vocal Exciter, Vocal Smooth and Vocal Limiter are not yet stored/applied as part of built-in preset profiles.
- Build and listening tests for all 14 presets are pending.


### Implementation update 28/11/2026 - Windows audio device selection (stage 1)
- Enabled the main-window playback device combo and connected it to JUCE AudioDeviceManager.
- The combo enumerates playback endpoints exposed by the currently selected Windows/JUCE audio backend and switches the active output device when the user selects one.
- The Audio Settings window continues to expose recording inputs and playback outputs through AudioDeviceSelectorComponent.
- Added guidance in Audio Settings to look for Windows recording endpoints named Stereo Mix or What U Hear when the installed sound driver provides them.
- Stereo Mix / What U Hear are recording inputs, not playback outputs. Their presence and names depend on the Windows audio backend and sound-card driver; they may be absent or disabled.
- This stage does not yet create a second simultaneous output, route processed audio into a recording endpoint, or guarantee that Stereo Mix captures the processed microphone signal.
- User build and hardware test are pending. Verify the playback list, switch between two available outputs if possible, and inspect the Recording device list in Audio Settings for Stereo Mix / What U Hear.


### Cap nhat 28/11/2026 - Viet hoa dau tieng Viet tren giao dien
- Chuyen cac chuoi tieng Viet khong dau trong giao dien chinh sang tieng Viet co dau: tieu de cac panel, nhan tham so, nut dieu khien, trang thai, ten preset, thong bao luu/nap cau hinh va hop thoai cai dat thiet bi.
- Giu nguyen ten cac module va thuat ngu ky thuat dang dung bang tieng Anh.
- Khong thay doi DSP, bo cuc giao dien hoac he thong Input/Output trong dot nay.
- VoiceVocalStudio.jucer da co compiler flag /utf-8 cho Visual Studio 2026; can Rebuild va kiem tra hien thi chu co dau tren may nguoi dung.
- Chua co ket qua build/test sau cap nhat.


## Cập nhật 28/11/2026 – Sửa mã hóa chuỗi tiếng Việt

- Chuyển toàn bộ ký tự tiếng Việt nằm trong chuỗi C++ ở `Source/MainComponent.cpp` và `Source/MainComponent.h` sang các byte UTF-8 dạng escape bát phân (`\\ooo`) để tránh trình biên dịch diễn giải sai bảng mã nguồn.
- Giữ nguyên nội dung hiển thị, tên module, giao diện và xử lý âm thanh; không thay đổi Input/Output routing.
- Đã kiểm tra lại: không còn ký tự ngoài ASCII bên trong các chuỗi ký tự C++ ở hai tệp trên. Cần người dùng Rebuild và kiểm tra trực tiếp trên Windows để xác nhận hiển thị.


## 28/11/2026 – Lỗi hiển thị tiếng Việt trong giao diện JUCE (đã xác định nguyên nhân, đã sửa mã nguồn)

### Triệu chứng
- Chữ tiếng Việt có dấu trong mã nguồn hiển thị bình thường ở Visual Studio, nhưng khi chạy ứng dụng thì một số chữ bị biến dạng hoặc thành ký tự ô vuông.
- Đã thử lưu mã nguồn UTF-8 và rebuild nhưng không khắc phục được. Vì vậy không kết luận đây là lỗi font hoặc lỗi bộ gõ/hiển thị của Windows.

### Nguyên nhân đã kiểm chứng
- Chuỗi ký tự UTF-8 dạng `const char*` truyền trực tiếp vào API JUCE có thể bị chuyển đổi theo mã ký tự không phù hợp, dẫn đến `juce::String` nhận sai nội dung.
- Thử nghiệm trực tiếp trên nhãn “THIẾT BỊ PHÁT ÂM THANH”: truyền chuỗi trực tiếp vẫn lỗi; bọc bằng `juce::String::fromUTF8("THIẾT BỊ PHÁT ÂM THANH")` thì ứng dụng hiển thị tiếng Việt có dấu chính xác.
- Đây là cách sửa đã được người dùng chạy thử và xác nhận thành công trên máy Windows/Visual Studio.

### Quy tắc bắt buộc khi viết/sửa giao diện về sau
- Mọi chuỗi tiếng Việt truyền vào API JUCE phải được bọc rõ ràng bằng `juce::String::fromUTF8("Nội dung tiếng Việt")`.
- Áp dụng cho cả `setText`, `setButtonText`, tên tham số, nhãn, nút, tooltip và chuỗi khởi tạo component.
- Giữ nguyên chữ Unicode tiếng Việt có dấu trực tiếp trong mã nguồn để dễ đọc, dễ bảo trì.
- Không quay lại dùng chuỗi UTF-8 truyền trực tiếp dưới dạng `const char*`; không thay bằng mã octal khó đọc.
- Khi thêm giao diện mới, phải rà soát cả chuỗi trong file `.cpp` và `.h`, không chỉ các lệnh `setText`.

### Phạm vi sửa và trạng thái
- Đã sửa `Source/MainComponent.cpp`: 94 vị trí/biểu thức chuỗi.
- Đã sửa `Source/MainComponent.h`: 15 vị trí/biểu thức chuỗi.
- Tổng cộng 109 vị trí/biểu thức được chuyển sang `juce::String::fromUTF8()`; đã rà soát không còn chuỗi octal UTF-8 trong hai file này.
- Đã cập nhật mã nguồn trên nhánh `main`. Không thay đổi DSP, xử lý âm thanh, bố cục hoặc hành vi điều khiển.
- Người dùng cần đồng bộ phiên bản mới, Rebuild Solution và kiểm tra toàn bộ giao diện. Chưa đánh dấu hoàn tất kiểm thử toàn bộ cho đến khi người dùng xác nhận.


## 28/11/2026 – Sửa lỗi kiểu dữ liệu danh sách tên cấu hình preset
- Sau khi chuyển chuỗi tiếng Việt sang `juce::String::fromUTF8()`, trình biên dịch báo lỗi không thể chuyển `juce::String` sang `const char* const` tại các dòng 1637–1641 trong `Source/MainComponent.cpp`.
- Nguyên nhân: mảng `presetNames` vẫn khai báo phần tử kiểu `const char* const`, trong khi các phần tử khởi tạo đã là `juce::String`.
- Đã sửa kiểu mảng thành `static const juce::String presetNames[14]` và dùng trực tiếp `presetNames[presetIndex]` khi ghép nội dung trạng thái.
- Chỉ sửa kiểu dữ liệu danh sách tên preset; không thay đổi giá trị preset, DSP, giao diện hoặc xử lý âm thanh.
- Đã cập nhật trên nhánh `main`; cần người dùng đồng bộ, Rebuild Solution và báo lại kết quả. Chưa xác nhận build thành công cho đến khi người dùng kiểm tra.


## 28/11/2026 – Xóa dấu Git conflict còn sót trong MainComponent.cpp
- Người dùng báo lỗi biên dịch: `syntax error: '<<'` tại dòng 1219.
- Kiểm tra mã nguồn trên nhánh `main` xác định còn sót ba dòng đánh dấu xung đột Git: `<<<<<<< HEAD`, `=======`, và `>>>>>>> 04b206659c481a305ceb2d60103ac8e76f88152f` ngay trước phần cấu hình `deviceLabel`.
- Đã xóa đúng ba dòng đánh dấu xung đột; giữ nguyên toàn bộ mã giao diện xung quanh.
- Đã cập nhật và tải lại kiểm tra Source/MainComponent.cpp trên `main`; phần mã quanh vị trí lỗi hiện liền mạch.
- Không thay đổi DSP, xử lý âm thanh, bố cục hoặc hành vi điều khiển.
- Người dùng cần Fetch origin → Pull origin → Rebuild Solution. Chưa xác nhận build thành công cho đến khi người dùng kiểm tra.


## 28/11/2026 – Cân chỉnh bố cục giao diện chính
- Chỉnh lại tỷ lệ và khoảng cách 8 panel trong `calculatePanelBounds()`, dành thêm không gian tối thiểu cho các cụm điều khiển.
- Thu gọn tiêu đề panel bằng `drawFittedText` để hạn chế cắt chữ ở các panel hẹp.
- Chuyển Compressor từ 4 núm trên một hàng sang bố cục 2 hàng × 2 cột để nhãn và điều khiển dễ đọc hơn.
- Không thay đổi DSP, tham số xử lý, preset, Input/Output, routing hoặc hành vi các nút.
- Chưa xác nhận build/runtime; cần Pull về máy và kiểm tra giao diện thực tế ở cửa sổ chính.


## 28/11/2026 – Đợt 2: làm mới diện mạo panel và núm điều khiển
- Thay phần vẽ panel phẳng bằng lớp vỏ kiểu thiết bị phòng thu: thân kim loại tối có chiều sâu, viền đôi, ánh cyan nhẹ, thanh tiêu đề riêng, đường phân cách và chi tiết ốc góc.
- Thiết kế lại rotary knob theo hướng núm kim loại bạc gia công, có bezel phát sáng, vòng mức cyan, vạch chia và kim chỉ thị rõ hơn.
- Giữ nguyên kích thước cửa sổ, bố cục component, giá trị tham số, DSP/audio callback, preset, Input/Output và routing.
- Đây là thay đổi giao diện đồ họa; cần người dùng Pull, Rebuild và gửi ảnh chụp để xác nhận mức độ khác biệt trên máy thực tế. Chưa xác nhận build/runtime.


## 28/11/2026 – Sửa lỗi biên dịch drawArc trong rotary knob
- JUCE `juce::Graphics` không có hàm `drawArc()`; thay đoạn vẽ cung highlight bằng `juce::Path::addCentredArc()` kết hợp `Graphics::strokePath()`.
- Giữ nguyên tâm, bán kính, góc bắt đầu/kết thúc, màu sắc và độ dày nét của cung sáng trên núm kim loại.
- Chỉ sửa phần vẽ giao diện trong `Source/MainComponent.cpp`; không thay đổi DSP, audio callback, tham số, preset hoặc Input/Output routing.
- Đã cập nhật mã nguồn trên nhánh `main`. Cần người dùng Fetch origin → Pull origin → Rebuild Solution để xác nhận lỗi compile đã hết; chưa xác nhận build thành công.


## 28/11/2026 – Tái thiết kế giao diện theo ảnh demo (đợt 1)
- Đã đối chiếu trực tiếp ảnh demo chuẩn và ảnh giao diện hiện tại trên GitHub.
- Làm rõ lại tỷ lệ 8 khu vực chính: Input/Output bên trái; EQ rộng ở trung tâm; Compressor và De-Esser xếp dọc bên phải; bốn nhóm Voice Enhance, Noise Gate, Tone Control và Reverb ở hàng dưới.
- Tinh chỉnh tỷ lệ panel, khoảng cách, chiều cao hàng điều khiển, vùng đồ thị EQ và vùng đặt 5 núm EQ để hạn chế chồng lấn.
- Bổ sung nền phổ âm thanh mang tính trang trí phía sau đường đáp tuyến EQ; đường đáp tuyến vẫn lấy trực tiếp từ 5 giá trị EQ hiện tại. Không thêm phân tích phổ vào audio callback.- Thiết kế công tắc ON/OFF dạng nút gạt phát sáng theo phong cách ảnh demo, áp dụng cho 8 nhóm chính và Monitor.
- Bổ sung vạch mức dB cạnh đồng hồ Input/Output và tăng độ rõ của tiêu đề panel.
- Giữ nguyên các điều khiển, tên tham số, preset, module nâng cao, xử lý DSP/audio callback, routing và hành vi chức năng. Không thay đổi thuật toán âm thanh.
- Chưa có kết quả build hoặc ảnh chụp sau khi người dùng cập nhật; cần Pull, Rebuild và đối chiếu trực tiếp trên màn hình thực tế.


## 28/11/2026 – Đợt 2: cân đối lại tỷ lệ và kích thước điều khiển giao diện chính
- Điều chỉnh lại vùng Header/Footer và khoảng trống dành cho hàng module để tăng diện tích làm việc thực tế cho các panel.
- Tăng tỷ lệ chiều cao vùng panel phía trên; phân bổ lại chiều cao Compressor và De-Esser để các cụm núm không bị ép quá thấp.
- Cân chỉnh lại chiều rộng cột Input/Output, EQ và cột xử lý bên phải; giữ bốn panel xử lý phía dưới có cùng kích thước.
- Điều chỉnh giới hạn kích thước núm EQ và các nhóm điều khiển nhỏ để tránh núm bị co quá mức khi panel thiếu chiều cao.
- Giữ nguyên kích thước cửa sổ 1280 × 800, các điều khiển, tham số, preset, DSP/audio callback, routing và hành vi chức năng.
- Đây là thay đổi bố cục giao diện trên mã nguồn; chưa có kết quả build/runtime. Người dùng cần Fetch origin → Pull origin → Rebuild Solution và gửi ảnh giao diện sau khi chạy để kiểm tra căn chỉnh thực tế.


## 28/11/2026 – Đợt 3: chống chồng lấn và đồng bộ kích thước núm vặn
- Sửa nguyên nhân trực tiếp gây đè núm: trước đây layoutSmallGroup ép chiều cao slider tối thiểu 58 px dù ô điều khiển thực tế có thể thấp hơn, khiến slider tràn sang hàng kế tiếp.
- Chuyển mỗi điều khiển trong các panel nhỏ sang ô bố trí riêng; kích thước núm vuông, tự co theo chiều rộng/cao thực tế của ô, bao gồm cả vùng hiển thị giá trị.
- Căn lại nhóm Input/Output và 5 núm EQ để slider không vượt khỏi vùng được cấp.
- Tăng tỷ lệ chiều cao panel Compressor lên 70% vùng cột phải để có thêm chỗ cho bố cục 2 × 2; De-Esser nhận phần còn lại.
- Không thay đổi DSP, tham số, preset, routing hoặc kích thước cửa sổ.
- Chưa có kết quả build/runtime; cần người dùng pull và kiểm tra giao diện thực tế.


## 28/11/2026 – Tái thiết kế giao diện chính theo phong cách Digital Studio / Hardware Rack
- Sao lưu nguyên trạng giao diện trước khi thiết kế lại tại:
  - `Backups/LegacyUI_20261128/MainComponent.cpp`
  - `Backups/LegacyUI_20261128/MainComponent.h`
- Thiết kế lại nền và panel theo phong cách thiết bị phòng thu kỹ thuật số: nền graphite tối, thanh tiêu đề gọn, viền kim loại mảnh, điểm nhấn cyan tiết chế.
- Bố cục mới gồm: Input/Output dạng cột bên trái; EQ lớn ở giữa phía trên; Compressor và De-Esser ở giữa phía dưới; bốn nhóm Voice Enhance, Noise Gate, Tone Control và Reverb chia thành lưới 2 × 2 bên phải.
- Cân chỉnh lại vùng điều khiển theo từng ô riêng: các núm trong cùng nhóm dùng kích thước đồng nhất, tính cả vùng hiển thị giá trị; giới hạn slider trong cell để tránh tràn sang hàng/cột kế bên.
- Giữ nguyên tên và kết nối điều khiển, thông số, preset, module nâng cao, DSP, audio callback, Input/Output routing và kích thước cửa sổ.
- Chỉ thay đổi phần vẽ panel và bố cục giao diện chính; không chỉnh thuật toán xử lý âm thanh.
- Đã cập nhật mã nguồn trên nhánh `main`. Chưa xác nhận build/runtime trên máy người dùng; cần Fetch origin → Pull origin → Rebuild Solution và chạy thử để kiểm tra giao diện thực tế.


## 28/11/2026 – Cân chỉnh kích thước núm, hàng nút chức năng và Header
- Giới hạn đường kính hai núm Input/Output để chúng không còn lấn át các điều khiển khác.
- Giới hạn riêng kích thước núm trong Compressor và De-Esser; các nhóm còn lại được phép dùng núm lớn hơn theo diện tích ô thực tế.
- Giảm chiều cao hàng module chức năng từ 32 px xuống 26 px; giảm nhẹ chiều cao các nút điều khiển ở Footer.
- Thu gọn Header còn khoảng 76–80 px; đưa nhãn và danh sách thiết bị phát âm thanh sát nhau, giảm chiều cao vùng chọn thiết bị.
- Tăng phần diện tích dọc cho vùng panel nhờ thu gọn Header và hàng module.
- Chỉ thay đổi bố cục/kích thước giao diện; không thay đổi DSP, tham số, preset, xử lý âm thanh hoặc routing.
- Chưa xác nhận build/runtime. Người dùng cần Fetch origin → Pull origin → Rebuild Solution và gửi ảnh mới để kiểm tra tỷ lệ núm và độ cân đối.


## 28/11/2026 – Thu gọn tổng thể cửa sổ và đồng bộ kích thước núm
- Giảm kích thước cửa sổ khởi tạo từ 1280 × 800 xuống 1180 × 720.
- Thu gọn chiều cao Header, Footer, hàng module chức năng và khoảng cách/margin giữa các panel để giảm diện tích trống.
- Thu nhỏ các nút module chức năng và các nút thao tác ở Footer; điều chỉnh lại vị trí để phù hợp vùng Footer thấp hơn.
- Đặt giới hạn kích thước núm thống nhất tối đa 56 px cho Input/Output, EQ và toàn bộ nhóm điều khiển; bỏ mức giới hạn nhỏ riêng cho Compressor/De-Esser. Kích thước cuối cùng vẫn được giới hạn theo ô bố trí để tránh chồng lấn.
- Thu gọn nhãn và vùng nội dung phía trên để dành thêm không gian cho núm vặn.
- Không thay đổi DSP, tham số, preset, audio callback hoặc Input/Output routing.
- Chưa xác nhận build/runtime. Cần người dùng Fetch origin → Pull origin → Rebuild Solution và kiểm tra giao diện thực tế.


## 01/12/2026 – Tái bố cục giao diện chính theo ảnh demo gốc
- Sao lưu trạng thái mã giao diện ngay trước đợt tái cấu trúc tại:
  - `Backups/PreDemoRebuild_20261201/MainComponent.cpp`
  - `Backups/PreDemoRebuild_20261201/MainComponent.h`
- Tái bố cục vùng chính theo đúng cấu trúc ảnh demo: Input/Output ở cột trái; EQ lớn ở giữa; Compressor và De-Esser xếp dọc ở cột phải; bốn panel Voice Enhance, Noise Gate, Tone Control và Reverb xếp thành một hàng ngang phía dưới.
- Phân bổ lại tỷ lệ các vùng và cách bố trí điều khiển: năm núm EQ cùng cỡ; các núm trong từng panel dưới dùng một hàng ba núm; Compressor có hai cột điều khiển; De-Esser có hai núm nằm ngang.
- Căn chỉnh lại thanh điều khiển cuối và hàng module nâng cao để phù hợp chiều cao cửa sổ hiện tại.
- Giữ nguyên lớp DSP, tham số, preset, audio callback, thiết bị và routing; chỉ thay đổi bố cục giao diện.
- Đã cập nhật mã nguồn trên nhánh `main`. Chưa xác nhận build/runtime; cần người dùng Fetch origin → Pull origin → Rebuild Solution và gửi ảnh chạy thực tế để đối chiếu tiếp với demo.


## 02/12/2026 – Thiết kế lại lớp đồ họa nền tảng (đợt 1)
- Sao lưu nguyên trạng trước khi chỉnh sửa tại:
  - `Backups/FullRedesign_20261202/MainComponent.cpp`
  - `Backups/FullRedesign_20261202/MainComponent.h`
- Viết lại hàm vẽ panel theo phong cách chassis thiết bị phòng thu: thân graphite có chiều sâu, viền kim loại kép, header riêng, điểm nhấn màu tiết chế, đèn trạng thái nhỏ và chi tiết vít góc.
- Viết lại `StudioKnobLookAndFeel::drawRotarySlider`: bezel kim loại nhiều lớp, vòng mức cyan, 21 vạch chia, mặt núm gradient kim loại, highlight và kim chỉ thị.
- Không thay đổi cấu trúc tham số, callback của slider, DSP, audio callback, preset, thiết bị hoặc routing.
- Đã cập nhật trực tiếp trên nhánh `main`; chưa có build/runtime test. Cần Fetch origin → Pull origin → Rebuild Solution để kiểm tra tương thích JUCE và chụp ảnh giao diện thực tế.
- Đây mới là đợt đồ họa nền tảng; EQ graph, meter, header/footer và đồng bộ các control khác vẫn cần hoàn thiện ở các đợt tiếp theo.


## 02/12/2026 – Thiết kế lại đồ họa studio (đợt 2)
- Hoàn thiện thêm fascia Header: nền graphite chuyển sắc, viền kim loại, đường sáng cyan mảnh; giảm cỡ chữ tiêu đề để phù hợp chiều cao header.
- Làm lại LED meter: rãnh tối, viền mảnh, segment rõ hơn, glow nhẹ cho segment đang sáng và phân cấp xanh/vàng/đỏ.
- Không thay đổi dữ liệu đo, thuật toán đo mức, DSP hoặc audio callback; meter vẫn dùng các giá trị atomic hiện có.
- Đã cập nhật trực tiếp trên `main`. Chưa có build/runtime test; cần kiểm tra trên Windows/Visual Studio.


## 02/12/2026 – Hoàn thiện đồ họa EQ (đợt 3)
- Làm lại nền EQ bằng gradient tối, viền inset và lưới tần số mảnh; tăng độ rõ của đường tham chiếu 0 dB.
- Đường đáp tuyến có lớp glow nhẹ và nét cyan chính; vùng fill chuyển sắc; marker từng band có vòng halo và tâm sáng.
- Giữ nguyên cách tính đáp tuyến đang hiển thị từ 5 giá trị EQ hiện tại; không thay đổi hệ số lọc hoặc xử lý âm thanh.
- Đã cập nhật trực tiếp trên `main`. Chưa build/test runtime; cần xác nhận trên Visual Studio trước khi coi giao diện hoàn thành.


## 02/12/2026 – Đồng bộ phong cách nút điều khiển studio (đợt 4)
- Bổ sung LookAndFeel riêng cho các nút TextButton: nền graphite chuyển sắc, góc bo gọn, viền kim loại, highlight khi rê chuột và trạng thái nhấn rõ ràng.
- Áp dụng đồng nhất cho hàng module nâng cao và các nút thao tác ở Footer (preset, xử lý, bypass, đặt lại, cài đặt).
- Giữ nguyên màu nhận diện từng nhóm nút, nội dung, kích thước, vị trí và hành vi callback.
- Không thay đổi DSP, audio callback, tham số, preset hoặc routing.
- Đã sao lưu hai tệp trước khi sửa tại `Backups/ButtonPolish_20261202/`.
- Đã cập nhật trực tiếp trên nhánh `main`; chưa có build/runtime test. Cần Rebuild trên Windows để xác nhận tương thích JUCE và kiểm tra hiển thị thực tế.

## 02/12/2026 – Cân chỉnh lại tỷ lệ panel và núm động lực học
- Tăng chiều rộng cột Nén âm thanh / Giảm âm xì từ 25% lên 28% vùng nội dung; giảm tương ứng chiều rộng EQ để bố cục cân đối hơn.
- Tăng phần chiều cao dành cho hàng panel trên bằng cách giảm tỷ lệ hàng panel dưới từ 36% xuống 30%.
- Chia lại cột phải theo tỷ lệ 60% cho Compressor và 40% cho De-Esser; giảm khoảng đệm phần nội dung và nhãn để núm có thêm diện tích, tránh tràn sang panel bên cạnh.
- Thu chiều ngang từng nút module nâng cao còn khoảng 2/3 ô bố trí, căn giữa trong ô thay vì kéo kín toàn bộ chiều ngang.
- Chỉ thay đổi layout và kích thước hiển thị; không thay đổi DSP, tham số, preset, audio callback, thiết bị hoặc routing.
- Chưa xác nhận build/runtime; cần Pull, Rebuild và gửi ảnh giao diện mới để kiểm tra thực tế.


## 02/12/2026 – Mở rộng EQ 7 dải và đồng bộ kích thước núm động lực học
- Nâng EQ từ 5 lên 7 dải: 80 Hz, 250 Hz, 500 Hz, 1 kHz, 2 kHz, 4 kHz và 12 kHz; hai dải mới 500 Hz và 2 kHz có núm Gain độc lập.
- Mở rộng mảng tham số và bộ lọc biquad lên 7 band; cập nhật tần số xử lý DSP, đường đáp tuyến, marker và số lượng điều khiển hiển thị.
- Giữ tương thích preset cũ theo cách đọc các thuộc tính đang có; preset tích hợp được mở rộng với hai dải mới đặt trung tính 0 dB, giữ nguyên giá trị 5 dải cũ.
- Thu nhỏ núm EQ để bố trí đủ 7 điều khiển bên dưới đồ thị.
- Tăng chiều cao cửa sổ khởi tạo lên 760 px và phân bổ lại chiều cao hàng panel trên; đặt giới hạn núm Nén âm thanh, Giảm âm xì và các nhóm hàng dưới cùng mức tối đa 58 px. Hai núm Input/Output không đổi.
- Không thay đổi thuật toán nén, de-esser, các module giọng hát khác, audio routing hoặc thiết bị.
- Chưa xác nhận build/runtime; cần Rebuild trên Windows, kiểm tra EQ 7 dải, nạp preset cũ/mới và xác nhận các núm không bị tràn.


## 02/12/2026 – Bổ sung mục Giới thiệu và thông tin liên hệ
- Thêm nút **GIỚI THIỆU** ở hàng Footer, cạnh nhóm lưu/quản lý preset để người dùng dễ tìm mà không làm chật Header.
- Khi nhấn, hiển thị hộp thoại giới thiệu ngắn về Voice Vocal Studio, slogan “Hát hay hơn - Truyền cảm hơn”, thông tin người phát triển và liên hệ:
  - Điện thoại: 0912500396
  - Email: tuanluongpham@gmail.com
- Dùng hộp thoại native của JUCE, không mở trình duyệt, không cần Internet và không can thiệp xử lý âm thanh.
- Đã sao lưu mã nguồn trước khi thay đổi tại `Backups/AboutContact_20261202/`.
- Chưa xác nhận build/runtime; cần Pull và Rebuild trên Visual Studio để kiểm tra nút Giới thiệu hiển thị vừa Footer và hộp thoại hoạt động.


## 02/12/2026 – Đồng bộ kích thước núm Nén âm thanh và Giảm âm xì
- Nguyên nhân núm động lực học nhỏ hơn: nhóm Nén âm thanh có 4 điều khiển chia 2 hàng, trong khi các panel dưới chỉ có một hàng; chiều cao mỗi ô của nhóm Nén bị giới hạn.
- Tăng chiều cao cửa sổ khởi tạo từ 760 lên 800 px để có thêm không gian bố trí.
- Giảm tỷ lệ hàng panel dưới từ 28% xuống 25%, nhường thêm chiều cao cho hàng panel trên.
- Tăng tỷ lệ chiều cao panel Nén âm thanh lên 64% cột phải, dành đủ chiều cao cho 2 hàng núm; Giảm âm xì nhận 36% còn lại.
- Giữ mục tiêu kích thước tối đa 58 px thống nhất giữa Nén âm thanh, Giảm âm xì và các panel điều chỉnh phía dưới; Input/Output giữ nguyên.
- Chưa xác nhận build/runtime; cần kiểm tra trực tiếp ở kích thước cửa sổ 1180 × 800 và độ phân giải màn hình thực tế.


## 02/12/2026 – Natural Tune / Hard Tune (giai đoạn thử nghiệm)
- Thêm lựa chọn Natural Tune và Hard Tune trong cửa sổ Pitch Correction.
- Natural Tune chuyển mục tiêu cao độ chậm hơn; Hard Tune phản hồi nhanh hơn để tạo hiệu ứng điện tử rõ hơn.
- Giữ nguyên Key, Scale, Correction Amount và Correction Speed.
- Giới hạn hiện tại: lõi pitch shifter vẫn là thuật toán delay-line đơn giản, hiệu chỉnh tối đa khoảng ±1 semitone. Hai chế độ mới chỉ điều chỉnh độ nhanh/mượt, chưa phải AutoTune chất lượng phòng thu và chưa sửa được lỗi hát lệch nhiều cung.
- Đã sao lưu mã nguồn trước khi sửa tại `Backups/AutoTuneReverb_20261202/`.
- Chưa build/runtime test. Reverb nâng cấp chuyên sâu chưa triển khai trong đợt này.


## 02/12/2026 – Bổ sung kiểu vang Room / Hall / Plate / Vocal Studio
- Thêm bộ chọn kiểu vang trong panel Tạo vang; bốn kiểu sử dụng cách phối hợp room size, damping và stereo width khác nhau của JUCE Reverb.
- Ba núm Mix, Room và Time hiện có tiếp tục điều khiển mức vang, độ rộng không gian và thời gian vang trong từng kiểu.
- Lưu ý giới hạn: JUCE Reverb hiện tại không cung cấp pre-delay, early-reflection độc lập hoặc diffusion điều chỉnh riêng; các mục này chưa được thêm giả lập bằng núm giao diện. Đây là nâng cấp voicing/preset cho lõi vang sẵn có, chưa phải một reverb convolution/algorithmic chuyên nghiệp hoàn chỉnh.
- Chưa build/runtime test; cần nghe thử từng kiểu với giọng khô và kiểm tra không bị clipping/đục tiếng.


## 02/12/2026 – Người dùng chạy thử Natural Tune / Hard Tune và các kiểu Reverb
- Người dùng đã chạy thử bản cập nhật và phản hồi ban đầu: **“khá hay”**.
- Đây là phản hồi nghe thử tích cực ban đầu; chưa có đánh giá chi tiết riêng cho từng chế độ Natural Tune, Hard Tune, Room, Hall, Plate và Vocal Studio.
- Giữ các giới hạn kỹ thuật đã ghi ở trên: pitch shifter hiện tại vẫn là thử nghiệm, giới hạn khoảng ±1 semitone; Reverb hiện dùng JUCE Reverb với các kiểu voicing, chưa có Pre-Delay/Early Reflections/Diffusion độc lập.
- Việc tiếp theo khi tiếp tục: hỏi và ghi nhận cụ thể chế độ AutoTune/Reverb nào nghe tốt, điểm nào cần chỉnh; ưu tiên cải thiện chất lượng DSP thực tế, không thêm núm điều khiển chưa có xử lý tương ứng.


## 02/12/2026 – Nâng nền tảng phát hiện cao độ AutoTune (giai đoạn 1)
- Sao lưu trạng thái trước thay đổi tại `Backups/AutoTuneFoundation_20261202/` gồm `MainComponent.h`, `MainComponent.cpp` và `TIENDO.md`.
- Thay bộ dò cao độ tương quan thô bằng bộ ước lượng F0 đơn âm dựa trên YIN: phân tích cửa sổ trượt 2048 mẫu, giảm mẫu theo cặp để tiết kiệm CPU, chuẩn hóa sai phân, nội suy đỉnh chu kỳ và kiểm tra độ tin cậy.
- Mở rộng khả năng nhận diện giọng xuống vùng 65 Hz và giữ vùng trên tới 1000 Hz; bỏ qua đoạn không đủ tuần hoàn/thấp năng lượng thay vì cố ép ra nốt.
- Cập nhật phân tích theo từng 1024 mẫu ngay trong vòng lặp để không bỏ qua các cửa sổ khi audio callback nhận block lớn; giữ toàn bộ bộ nhớ cố định, không cấp phát hoặc khóa trong callback.
- Giữ mục tiêu nốt theo Key/Scale hiện có; giữ ngắn mục tiêu trước đó qua khoảng ngắt âm rất ngắn để tránh nhấp nháy nốt ở ranh giới âm tiết.
- Tối ưu PitchShifter bằng cách cache hệ số smoothing và wet-mix; không gọi `std::exp` lặp lại cho từng sample khi thông số không đổi.
- **Giới hạn còn lại:** bộ dịch cao độ đầu ra hiện vẫn là delay-line shifter thử nghiệm, giới hạn khoảng ±1 semitone; chưa phải PSOLA/phase-vocoder hoặc AutoTune chất lượng thương mại. Đợt này cải thiện phát hiện F0 và giảm chi phí callback, không thể cam kết đã loại bỏ hoàn toàn tiếng rung/giật.
- Chưa build hoặc nghe thử trên máy Windows. Cần Pull và Rebuild Solution; kiểm tra giọng nam trầm, nốt cao, âm ngân, phụ âm và CPU trước khi quyết định bước thay lõi pitch-shifting.

- Bổ sung giai đoạn làm đầy đủ cửa sổ 2048 mẫu trước lần ước lượng đầu tiên, tránh kết quả F0 giả do nửa cửa sổ ban đầu còn bằng 0.


## 02/12/2026 – Thay cửa sổ Pitch Correction bằng giao diện AutoTune chuyên dụng
- Thay toàn bộ cửa sổ Pitch Correction cũ bằng cửa sổ **AUTOTUNE – Hiệu chỉnh cao độ giọng hát trực tiếp**, kích thước khởi tạo 760 × 620 px.
- Bố cục mới gồm công tắc AutoTune ON/OFF; chọn Key; chọn Scale (Major, Natural Minor, Chromatic); chọn Natural Tune/Hard Tune; hai núm Mức hiệu chỉnh và Tốc độ bắt nốt.
- Bổ sung khu vực hiển thị nốt đang hát, nốt đích và thước sai lệch cao độ theo cent, cập nhật liên tục từ dữ liệu detector hiện có.
- Việt hóa các nhãn chính và làm lại nền/panel theo tông studio tối, cyan/teal.
- Giữ nguyên các atomic parameter và kết nối DSP hiện có; không thay thuật toán dò YIN, pitch shifter, audio callback, preset hoặc routing trong đợt giao diện này.
- **Giới hạn kỹ thuật:** giao diện mới không đồng nghĩa lõi dịch cao độ đã đạt chất lượng AutoTune thương mại. Bộ dịch hiện vẫn là delay-line thử nghiệm với phạm vi hiệu chỉnh nhỏ; cần thay lõi pitch-shifting ở giai đoạn tiếp theo và nghe thử thực tế.
- Đã sao lưu trước khi sửa tại `Backups/AutoTuneUI_20261202/` gồm `MainComponent.cpp`, `MainComponent.h`, `TIENDO.md`.
- Đã cập nhật trực tiếp trên nhánh `main`. Chưa build/runtime test trên Windows; cần Pull, Rebuild Solution và kiểm tra giao diện, thao tác ON/OFF, Key/Scale, hai chế độ Tune và hiển thị nốt.


## 02/12/2026 – Mở rộng cửa sổ AutoTune thành AutoTune Studio
- Sao lưu nguyên trạng trước khi sửa tại \`Backups/AutoTuneStudio_20261202/MainComponent.cpp\` và \`Backups/AutoTuneStudio_20261202/TIENDO.md\`.
- Thay cửa sổ AutoTune cơ bản bằng bố cục hai vùng: bảng điều khiển bên trái và khu vực phân tích cao độ bên phải.
- Bổ sung biểu đồ theo dõi đường cao độ giọng hát và nốt mục tiêu theo thời gian (lịch sử khoảng 5 giây, cập nhật 15 lần/giây) dựa trên dữ liệu detector hiện có.
- Bổ sung bàn phím piano ảo hai quãng tám, đánh dấu nốt đang hát và nốt mục tiêu; bổ sung số Cent và thước sai lệch.
- Bổ sung ba cấu hình nhanh Tự nhiên, Mượt nhẹ và Hard Tune. Các cấu hình chỉ thay đổi những tham số đang thực sự được nối với DSP: Correction Amount, Retune Speed và Natural/Hard style.
- Giữ nguyên Key, Scale, công tắc AutoTune và hai tham số hiện có; không tạo núm giả cho Humanize, Flex Tune, Formant hoặc Vibrato vì lõi DSP chưa hỗ trợ các chức năng đó.
- Không thay đổi YIN detector, pitch shifter, audio callback, preset hệ thống, routing hoặc các module khác.
- Cửa sổ đặt kích thước khởi tạo 920 × 720 px. Chưa build/runtime test; cần Pull, Rebuild và kiểm tra biểu đồ, bàn phím, các cấu hình nhanh, thao tác ON/OFF và hiệu năng trên Windows.


## 02/12/2026 – Nâng cấp Reverb và bổ sung Echo
- Sao lưu nguyên trạng ba tệp trước khi sửa tại \`Backups/ReverbEcho_20261202/\`.
- Gỡ panel **Điều chỉnh âm sắc** khỏi giao diện chính để không trùng chức năng với EQ 7 băng tần; bố cục hàng dưới đổi từ 4 panel sang 3 panel rộng hơn: Cải thiện giọng hát, Cổng chặn tiếng ồn, Tạo vang.
- Mở rộng khu vực Tạo vang để bố trí riêng hai hàng điều khiển Reverb và Echo; giữ bộ chọn Room/Hall/Plate/Vocal Studio và các núm Reverb hiện có.
- Bổ sung công tắc Echo độc lập cùng ba điều khiển có nối DSP: Echo Mix (0–100%), Delay (70–650 ms), Feedback (0–75%).
- Thêm Echo delay-line xử lý realtime, bộ nhớ cấp phát cố định, nội suy đọc trễ, làm mượt lượng wet và thời gian trễ; giới hạn feedback để tránh tự dao động.
- Echo được trộn theo đường wet song song, giữ nguyên tín hiệu dry; Echo và Reverb có thể chạy đồng thời. Khi Echo tắt, lượng wet giảm dần và feedback ngừng tiếp tục nuôi vòng lặp.
- Reverb vẫn giữ nguyên engine JUCE hiện tại và các kiểu vang; đợt này không thay thuật toán Reverb cốt lõi.
- Tone Control DSP cũ được ngừng sử dụng trong đường tín hiệu; EQ 7 băng tần vẫn là nơi điều chỉnh âm sắc chính. Dữ liệu điều khiển Tone Control cũ còn trong mã để tránh thay đổi cấu trúc preset ngoài phạm vi.
- Chưa build hoặc nghe thử trên Windows. Cần kiểm tra tiếng lặp, thời gian delay, feedback, chuyển bật/tắt Echo, chạy đồng thời Reverb + Echo, không clipping và tải CPU.

- Bổ sung cửa sổ Reverb nâng cao với hai thông số thực sự tác động tới JUCE Reverb: Damping (độ hấp thụ âm cao/độ tối của đuôi vang) và Stereo Width (độ rộng không gian). Thông số được cập nhật vào Reverb khi thay đổi, kết hợp với đặc tính của kiểu Room/Hall/Plate/Studio.
- Tăng chiều cao hàng dưới lên khoảng 40% vùng nội dung (giới hạn 210–260 px) để hai hàng núm Reverb/Echo đủ không gian, tránh núm quá nhỏ trong cửa sổ chính.

## 02/12/2026 – Sửa lỗi biên dịch sau khi gỡ Tone Control
- Xóa đoạn xử lý DSP Tone Control còn sót trong audio callback (toneActive / toneFilters) sau khi module Tone Control đã được ngừng sử dụng.
- Giữ nguyên EQ 7 băng tần và toàn bộ đường xử lý Reverb/Echo; không thay đổi các tham số hoặc routing khác.
- Đây là sửa lỗi định danh không còn khai báo; chưa xác nhận build trên máy Windows. Cần Pull và Rebuild Solution để kiểm tra.

## 02/12/2026 – Thu gọn tiêu đề, công tắc và bố cục Reverb/Echo
- Thu chiều cao dải tiêu đề của các panel, giảm cỡ chữ và thu nhỏ điểm nhấn để dành thêm diện tích cho vùng điều khiển.
- Thu nhỏ các công tắc ON/OFF của nhóm xử lý và công tắc theo dõi âm thanh; giữ nguyên trạng thái, callback và logic bật/tắt.
- Sắp xếp lại panel Reverb/Echo: thanh chọn kiểu vang, nút Nâng cao và công tắc Echo nằm trên cùng một hàng; ba điều khiển Reverb và ba điều khiển Echo được tách thành hai hàng riêng có khoảng cách rõ ràng.
- Chỉ thay đổi giao diện và kích thước bố trí; không thay đổi thuật toán DSP, tham số, preset hoặc audio routing.
- Chưa xác nhận build/runtime trên Windows; cần Pull và Rebuild Solution để kiểm tra hiển thị thực tế.


## 02/12/2026 – Tách Echo và Reverb thành bốn panel, mở rộng chiều cao giao diện
- Sao lưu nguyên trạng trước khi sửa tại `Backups/FourPanels_20261202/` gồm `MainComponent.cpp`, `MainComponent.h` và `TIENDO.md`.
- Chia hàng panel dưới thành bốn khoang độc lập theo thứ tự: Cải thiện giọng hát, Cổng chặn tiếng ồn, Echo, Reverb.
- Chuyển công tắc Echo và ba điều khiển Mix / Delay / Feedback sang khoang Echo riêng; khoang Reverb chỉ còn bộ chọn Room/Hall/Plate/Vocal Studio, nút Nâng cao và ba điều khiển Mix / Room / Time.
- Tăng chiều cao cửa sổ chính từ 1180 × 800 lên 1180 × 850 px và tăng tỷ lệ hàng panel dưới lên 45% (giới hạn 270–310 px), đồng thời tính lại bốn chiều rộng panel và khoảng cách để không chồng lấn.
- Giữ nguyên các tham số, callback, DSP Echo/Reverb, Compressor, De-Esser, EQ, preset và audio routing. Đây là thay đổi bố cục/kích thước giao diện.
- Chưa build/runtime test trên Windows. Cần Fetch/Pull, Rebuild Solution và kiểm tra đặc biệt khoang De-Esser không còn tràn/chồng lấn, bốn panel dưới hiển thị đủ tiêu đề và núm điều khiển.


## 02/12/2026 – Sửa lại phân tầng chiều cao panel và đồng bộ panel Echo
- Sao lưu nguyên trạng ba tệp trước khi sửa tại `Backups/LayoutFix_20261202/`.
- Tăng cửa sổ chính từ 1180 × 850 lên 1180 × 900 px để tạo thêm chiều cao thực cho toàn bộ bố cục.
- Không dùng phần tăng thêm để phóng hàng panel dưới lên trên: hàng bốn panel dưới được giữ khoảng 285–300 px và neo thấp hơn theo đáy cửa sổ; vùng panel trên vì thế có thêm chiều cao.
- Điều chỉnh tỷ lệ cột phải: Compressor chiếm 58%, De-Esser nhận phần còn lại. Mục tiêu là tăng chiều cao thực cho De-Esser, giúp các núm và hộp giá trị không bị chèn; Compressor vẫn đủ hai hàng núm.
- Vẽ panel Echo bằng cùng khung, header, viền và tiêu đề như các panel còn lại. Chuyển công tắc Echo sang cùng StudioToggleLookAndFeel, cùng kích thước/vị trí góc phải header như các công tắc panel khác.
- Đổi tiêu đề Reverb thành “TẠO VANG / REVERB” vì Echo đã có panel riêng. Ba núm Echo vẫn là Mix / Delay / Feedback; ba núm Reverb vẫn là Mix / Room / Time.
- Không thay đổi DSP, giá trị tham số, callback xử lý âm thanh, preset hoặc routing.
- Chưa build/runtime test trên Windows. Cần Pull, Rebuild Solution và kiểm tra trực tiếp chiều cao De-Esser, khoảng cách giữa bốn panel dưới, panel Echo và công tắc ON/OFF.


## 02/12/2026 – Thu chiều cao bốn panel dưới còn một nửa
- Theo yêu cầu, giảm hàng bốn panel dưới (Cải thiện giọng hát, Cổng chặn tiếng ồn, Echo, Tạo vang/Reverb) từ khoảng 285–300 px xuống cố định 150 px, tức xấp xỉ một nửa.
- Giữ nguyên vị trí neo theo đáy cửa sổ và kích thước cửa sổ chính 1180 × 900; phần chiều cao được giải phóng chuyển cho vùng panel phía trên.
- Thu nhỏ núm Echo và Reverb để phù hợp chiều cao mới; giữ nguyên tiêu đề, công tắc, nhãn, các nút chọn kiểu vang và chức năng điều khiển.
- Không thay đổi DSP, tham số, preset, callback hoặc routing.
- Đã sao lưu ba tệp trước khi sửa tại `Backups/LowerPanelsHalf_20261202/`.
- Chưa build/runtime test trên Windows; cần Pull, Rebuild Solution và kiểm tra bốn panel thấp hơn rõ rệt, các núm/nhãn không chồng lấn.


## 02/12/2026 – Đồng bộ giao diện núm Echo với Cải thiện giọng hát
- Panel Echo dùng cùng cách bố trí 3 cột, chiều cao nhãn 15 px và công thức kích thước núm (giới hạn 34–58 px) như nhóm núm của panel Cải thiện giọng hát.
- Nhãn Echo Mix, Delay, Feedback chuyển sang font đậm 9.5 px, giữ màu và căn giữa như nhãn điều khiển hiện có.
- Không thay đổi phạm vi giá trị, suffix, callback, DSP, preset hoặc routing của Echo.
- Đã sao lưu trước khi sửa tại `Backups/EchoKnobStyle_20261202/`.
- Chưa build/runtime test trên Windows.


## 02/12/2026 – Đồng bộ kiểu vẽ núm xoay Echo với núm Studio
- Khắc phục điểm còn thiếu ở lần đồng bộ trước: Echo mới chỉ giống kích thước/bố cục, nhưng chưa gắn `StudioKnobLookAndFeel`, nên JUCE vẫn vẽ núm theo kiểu mặc định.
- Gắn cả ba núm Echo Mix, Delay và Feedback vào đúng `StudioKnobLookAndFeel` đang dùng cho Cải thiện giọng hát và Cổng chặn tiếng ồn; đồng bộ góc xoay, vạch chỉ thị, vòng cung giá trị, viền kim loại và phần hiển thị số.
- Đồng bộ nhãn 11 px đậm, màu sáng, căn giữa; hộp giá trị 76 × 20 px. Giữ nguyên miền giá trị, đơn vị, callback và DSP Echo.
- Đặt vòng đời LookAndFeel dài hơn vòng đời các slider để tránh con trỏ giao diện treo khi hủy component.
- Đã sao lưu trước khi sửa tại `Backups/EchoRotaryLookAndFeel_20261202/`.
- Chưa build/runtime test trên Windows.


## 02/12/2026 – Việt hóa nhãn ba núm Echo
- Đổi nhãn `ECHO MIX` thành **ĐỘ HIỆN DIỆN**, `DELAY` thành **THỜI GIAN TRỄ**, `FEEDBACK` thành **ĐỘ LẶP**.
- Giữ nguyên font chữ đậm, màu sáng, căn giữa và kiểu núm xoay Studio đã đồng bộ ở bước trước.
- Chỉ thay nội dung nhãn giao diện; không thay đổi miền giá trị, đơn vị, callback hoặc DSP Echo.
- Đã sao lưu ba tệp trước khi sửa tại `Backups/EchoLabelsVietnamese_20261202/`.
- Chưa build/runtime test trên Windows; cần Pull và Rebuild Solution để kiểm tra dấu tiếng Việt và độ vừa nhãn trong panel Echo.



## 02/12/2026 – Giai đoạn 1: tách Main Output và Monitor Output
- Sao lưu nguyên trạng `Source/MainComponent.h`, `Source/MainComponent.cpp` và `TIENDO.md` trước khi sửa tại `Backups/DualOutputStage1_20261202/`.
- Bổ sung một Monitor Output độc lập thông qua AudioDeviceManager và AudioSourcePlayer riêng; tín hiệu sau toàn bộ chuỗi Vocal DSP được đưa qua FIFO SPSC không khóa sang thiết bị Monitor.
- Main Output tiếp tục chạy trên AudioAppComponent/deviceManager hiện tại; công tắc Monitor chỉ bật/tắt việc cấp tín hiệu cho Monitor Output, không còn xóa buffer hoặc dừng DSP/Main Output.
- Thêm lựa chọn thiết bị Monitor Output và thanh Monitor Mix riêng trong Cài đặt âm thanh; Master Volume hiện tại vẫn điều khiển Main Mix.
- Main Mix (Master Volume) và Monitor Mix được tách gain sau chuỗi DSP chung; mỗi đường có trạng thái giới hạn đỉnh riêng. Thay đổi fader Main không còn kéo âm lượng Monitor theo và ngược lại.
- Monitor Output mặc định tắt để tránh phát trùng hai đường khi hai manager mở cùng thiết bị mặc định; người dùng chọn thiết bị nghe riêng trong Cài đặt rồi bật Monitor.
- **Chưa hoàn tất:** Input 2/nguồn nhạc nền và bộ trộn nhạc vào cả Main Mix + Monitor Mix chưa triển khai trong giai đoạn này. Chưa build/runtime test trên Windows; cần kiểm tra mở đồng thời hai thiết bị, FIFO, và tương thích driver (đặc biệt ASIO/exclusive mode).

## 02/12/2026 – Sửa lỗi hiển thị tiếng Việt trong cửa sổ AutoTune
- Chuẩn hóa các chuỗi tiếng Việt của AutoTune bằng `juce::String::fromUTF8`, gồm nhãn, lựa chọn preset và thang âm; tránh phụ thuộc code page mặc định của MSVC/Windows.
- Chọn font Segoe UI cho các nhãn, tiêu đề và trạng thái trong cửa sổ AutoTune để hiển thị dấu tiếng Việt ổn định.
- Không thay đổi thuật toán YIN, pitch shifter, tham số, callback âm thanh hoặc routing.
- Đã sao lưu nguyên trạng trước khi sửa tại `Backups/AutoTuneVietnameseFont_20261202/`.
- Chưa build/runtime test trên Windows; cần Pull và Rebuild Solution để xác nhận hiển thị tiếng Việt.


## 02/12/2026 – Làm rõ cấu trúc Virtual Mixer và ngăn Monitor tự chọn loa mặc định
- Sao lưu nguyên trạng ba tệp tại `Backups/VirtualMixerClarity_20261202/` trước khi chỉnh sửa.
- Cửa sổ Cài đặt âm thanh được sắp xếp lại theo sơ đồ 2 Input / 2 Output: INPUT 1 – Micro; INPUT 2 – Nhạc nền; OUTPUT 1 – Main Output; OUTPUT 2 – Monitor Output; Monitor Mix có fader riêng.
- INPUT 2 hiện được ghi rõ là **chưa triển khai**, không tạo lựa chọn giả hoặc hiển thị như một đầu vào đã hoạt động. Main Output hiển thị thiết bị đang chọn và tiếp tục được chọn tại danh sách OUTPUT 1 trên cửa sổ chính.
- Monitor Output không còn chủ động mở thiết bị phát mặc định của Windows khi khởi động. Trạng thái ban đầu không có thiết bị Monitor; người dùng phải chọn thiết bị ở khu vực OUTPUT 2 trong Cài đặt âm thanh.
- Khi bật Monitor mà chưa chọn/không còn thiết bị Monitor đang mở, công tắc tự trở về TẮT và báo rõ cần chọn thiết bị. Khi tắt Monitor, Main Output tiếp tục hoạt động.
- Chỉ thay đổi giao diện, trạng thái khởi tạo và kiểm tra điều kiện bật Monitor; không bổ sung capture nhạc nền, không thay thuật toán Vocal DSP hoặc Main Mix.
- Chưa build/runtime test trên Windows. Cần kiểm tra: khởi động không phát ra Soundbar ngoài ý muốn; chọn tai nghe ở OUTPUT 2 rồi bật Monitor; đổi OUTPUT 1 không làm đổi OUTPUT 2; tắt Monitor nhưng Main Output vẫn phát.


## 17/12/2026 – Thiết kế lại giao diện cửa sổ chính theo phong cách thiết bị audio chuyên nghiệp
- Sao lưu nguyên trạng `Source/MainComponent.h`, `Source/MainComponent.cpp` và `TIENDO.md` tại `Backups/ModernRedesign_20261217/`.
- Làm mới bảng màu nền graphite/obsidian, bổ sung nền tối có ánh sáng sân khấu mờ (ambient glow) và vignette mềm.
- Vẽ lại panel theo phong cách chassis kim loại xước: viền kim loại gradient, đường sáng cạnh trên, header ribbon có vạch nhấn phát sáng và đèn báo trạng thái có quầng sáng.
- Vẽ lại núm xoay: bóng đổ nhiều lớp, bezel kim loại bạc, thang chia khắc, cung giá trị phát sáng, mặt núm xoay có lớp highlight và vòng khía đồng tâm.
- Vẽ lại công tắc gạt dạng pill có glow khi bật, nút bấm có hiệu ứng bóng và viền sáng khi rê chuột.
- Thêm LookAndFeel riêng cho hộp chọn (ComboBox) với nền gradient tối, viền phát sáng khi có focus và mũi tên cyan.
- Vẽ lại header (logo micro trong huy hiệu bo góc) và footer (docking bay tối với viền sáng).
- Không thay đổi DSP, tham số, preset, audio callback, bố cục hay routing.
- Kết quả build: `MSBuild` cấu hình Release x64 thành công ngày 17/12/2026, tạo `Builds/VisualStudio2026/x64/Release/App/VoiceVocalStudio.exe`.
- Chưa chạy thử giao diện trên màn hình thực tế; cần người dùng mở ứng dụng và kiểm tra bố cục, màu sắc, độ vừa chữ tiếng Việt.

## 17/12/2026 – Thiết kế lại giao diện cửa sổ chính theo phong cách kính neon (Aurora Glass)
- Sao lưu nguyên trạng `Source/MainComponent.cpp`, `Source/MainComponent.h` và `TIENDO.md` tại `Backups/AuroraGlass_20261217/`.
- Đổi hẳn phong cách: nền tối tím-xanh với các mảng sáng aurora (tím, cyan, hồng) và vignette tối ở viền.
- Panel chuyển sang dạng thẻ kính mờ bo tròn 18 px: viền sáng gradient, quầng màu theo từng panel, thanh nhấn màu ở đầu tiêu đề, đèn báo dạng quả cầu phát sáng; bỏ ốc vít và vân kim loại xước.
- Mỗi panel có màu nhấn riêng: Input cyan, EQ tím, Compressor hồng, De-Esser cam, Voice Enhance xanh lá, Noise Gate xanh dương, Echo chàm, Reverb tím hồng.
- Vẽ lại núm xoay: thân kính tối bóng, vòng cung giá trị gradient tím → cyan có quầng sáng, vạch chỉ trắng phát sáng ở đầu, tâm núm gradient.
- Vẽ lại công tắc: dạng gạt phẳng, khi bật nền gradient tím → cyan, nút gạt trắng; khi tắt nền mờ viền nhạt.
- Vẽ lại nút bấm: bo tròn dạng viên thuốc, gradient màu mới (tím, xanh, cam, ngọc), highlight kính ở nửa trên; hộp chọn dạng viên thuốc kính có viền cyan khi focus.
- Vẽ lại header (huy hiệu gradient tím → cyan, logo micro trắng, sóng âm gradient) và footer (dock kính có đường viền trên gradient tím → cyan).
- Đồ thị EQ, đồng hồ LED và thanh trượt Main Mix được đổi màu theo bảng màu mới.
- Không thay đổi DSP, tham số, preset, audio callback, bố cục hay routing.
- Kết quả build: `MSBuild` cấu hình Release x64 thành công ngày 17/12/2026, tạo `Builds/VisualStudio2026/x64/Release/App/VoiceVocalStudio.exe`.
- Đã mở thử bản Release và chụp màn hình: giao diện mới hiển thị đúng, chữ tiếng Việt không bị cắt. Lưu ý: các bản exe cũ ở `Builds/VisualStudio2026/x64/Debug/App/` và `Installer/Payload/` vẫn là giao diện cũ.

## 17/12/2026 – Đồng bộ giao diện Aurora Glass cho các cửa sổ con (AutoTune, Voice Leveling, Reverb nâng cao, Cài đặt âm thanh...)
- Sao lưu nguyên trạng `Source/MainComponent.cpp`, `Source/MainComponent.h` và `TIENDO.md` tại `Backups/InnerWindowsGlass_20261217/`.
- Thêm các hàm dùng chung trong `MainComponent.cpp`: `drawAuroraBackdrop` (nền tím-xanh có mảng sáng aurora và vignette), `drawGlassCard` (thẻ kính mờ có viền sáng, vạch nhấn màu, tiêu đề) và `drawModuleWindow` (nền + thẻ kính + dải tiêu đề cho cửa sổ mô-đun nhỏ).
- Thêm `StudioDialogLookAndFeel` dùng chung cho các cửa sổ con: kế thừa kiểu núm xoay, nút bấm, hộp chọn của cửa sổ chính; vẽ mới công tắc dạng gạt (tím → cyan khi bật) và thanh trượt ngang (rãnh tối, phần đã chọn gradient tím → cyan, nút trượt trắng có quầng sáng); đặt màu nền cho popup menu, ô nhập liệu, thanh cuộn.
- Gắn LookAndFeel mới cho toàn bộ cửa sổ con: Reverb nâng cao, AutoTune, Vocal Leveling, Vocal Limiter, Warmth & Body, Vocal Clarity, Breath Control, Vocal Exciter, Vocal Smooth, cửa sổ mô-đun chưa kết nối và Cài đặt thiết bị âm thanh.
- Vẽ lại nền các cửa sổ con theo phong cách Aurora Glass; AutoTune dùng thêm hai thẻ kính cho khung Điều khiển và Phân tích cao độ, đổi màu đồ thị cao độ, bàn phím piano và thước cent theo bảng màu mới.
- Đặt màu tối tím cho hộp thoại Giới thiệu, hộp thoại đổi tên cấu hình và menu popup của JUCE (qua LookAndFeel mặc định).
- Không thay đổi DSP, tham số, preset, audio callback, bố cục hay routing.
- Kết quả build: `MSBuild` cấu hình Release x64 thành công ngày 17/12/2026.
- Đã mở thử và chụp màn hình các cửa sổ AutoTune, Vocal Leveling, Reverb nâng cao, Cài đặt thiết bị âm thanh và Giới thiệu: giao diện mới hiển thị đúng.
- Ghi chú: cửa sổ AutoTune vốn đã thiếu một số nhãn và hai núm (Mức hiệu chỉnh, Tốc độ bắt nốt) từ trước vì các thành phần này chưa được thêm vào cửa sổ; không thuộc phạm vi thay đổi giao diện lần này.

## 17/12/2026 – Restyle giao diện theo ảnh tham chiếu (tối xanh-đen, núm kim loại xanh)

- Người dùng gửi ảnh giao diện mong muốn (Voice Vocal Studio tối xanh-đen, núm xoay kim loại xanh).
- Đã đổi palette chính từ tím-xanh neon sang xanh-đen kim loại: bgTop/bgBottom, panelTop/panelBottom, edge, blue, cyan, violet, pink; cập nhật drawPanel, knob face, toggle, combo/popup, header paint.
- Giữ nguyên bố cục, DSP, tham số, preset, audio callback, routing. Bố cục khác ảnh ở: EQ 7 dải (ảnh 5), bảng Echo (ảnh Tone Control), hàng nút module vẫn còn.
- Build Release x64 thành công; đã mở bản mới và chụp màn hình xác nhận giao diện tối xanh-đen.
- File chạy: Builds\VisualStudio2026\x64\Release\App\VoiceVocalStudio.exe

## 18/12/2026
- Đóng gói installer: Installer/Output/VoiceVocalStudio_Setup.exe (Inno Setup 7).
- Thêm kéo thả cửa sổ chính bằng chuột (mouseDrag di chuyển cửa sổ).
- Bỏ thanh tiêu đề cửa sổ chính (title bar height 0), giữ nút cực tiểu và tắt X tùy chỉnh.
- Các cửa sổ phụ (cài đặt, module) chỉ còn nút tắt X (useNativeTitleBar false).
- Đổi kiểu vẽ: núm xoay vành xanh đầy đủ, LED sáng hơn, EQ dày hơn, panel/nút về tông xanh.
- Đổi nhãn header/thanh công cụ gần ảnh: Thiết bị âm thanh, Đã kết nối 48 kHz - 24 bit, Master Volume, Lưu Preset, Bypass, Reset, Cài đặt.
- Chép bản mới vào Debug/App và Installer/Payload.
 – Tinh chỉnh kiểu dáng núm xoay, LED meter và EQ theo ảnh tham chiếu

- Sao lưu trước sửa tại `Backups/StyleMatch_20261218/`.
- Chỉ thay đổi kiểu vẽ, giữ nguyên bố cục, DSP, tham số, preset, audio callback, routing.
- Núm xoay: mặt núm đổi sang kim loại xanh (gradient xanh sáng → xanh đậm, viền kim loại, tâm tối), giữ vòng cung và vạch chia.
- Toggle: pill bật đổi gradient từ tím → cyan sang xanh → cyan.
- EQ: các điểm nút trên đồ thị lớn hơn, màu theo dải (cam/vàng/xanh lá/xanh dương/hồng), viền đậm hơn.
- LED meter giữ gradient xanh lá → vàng → đỏ; không đổi bố cục.
- Build Release x64 thành công; đã mở và chụp màn hình bản mới.
- File chạy: `Builds/VisualStudio2026/x64/Release/App/VoiceVocalStudio.exe`.
