# 玩偶抬升裝置 • 早上開工指南

[English](README.md) · [ไทย](README.th.md) · 繁體中文（台灣）

採用方案 A，另可選配兩片腋下壓力感測片。先由負責人決定硬體配置，再採購或列印。請先看[採購清單](BOM.zh-TW.md)、[接線指南](WIRING.zh-TW.md)與[機構說明](mechanics/README.zh-TW.md)。不需要相機、XIAO 或雲端服務。

**僅限在有人看顧的工作台上使用柔軟的玩偶。** 雙手遠離機構，另設支撐防止玩偶上半身掉落。燒錄、重設或切換序列埠時，請關閉伺服馬達電源。第一筆 PWM 命令假設抬臂在 1500 µs 時為水平。由於沒有位置回授，初次回中時可能突然轉動。請先拆下舵盤再回中。軟體執行 STOP 或 ESTOP 後，馬達仍可能維持扭力。請裝設伸手可及的實體斷電開關。

## 選擇配置

| 配置 | 燒錄方式 | 接線 |
|---|---|---|
| 完整版 | 先燒錄 [ESP32](firmware/lift_esp32/lift_esp32.ino)，再燒錄 [Wio](firmware/wio_display/wio_display.ino)，STANDALONE 設為 0 | 感測器和 PWM 接 ESP32，Wio 只接 USB 供電 |
| 沒有 Wio 或無線連線異常 | 只燒錄 ESP32 | 使用 USB 序列埠監控視窗或[網頁儀表板](web/index.html) |
| 沒有額外的 ESP32 | 燒錄 Wio，STANDALONE 設為 1 | 使用 Wio 排針和內建按鍵，也可透過 USB 使用網頁儀表板 |
| 先測機構 | 在驅動馬達的控制板上將 USE_CELL 和 USE_PADS 都設為 0 | 僅限空載。此時沒有力道上限保護。加載前請還原設定並重新燒錄。 |
| 只測壓力感測片 | USE_CELL 設為 0，USE_PADS 設為 1 | 不接伺服馬達，觀察左右感測片的讀值。 |

若使用 UNO 外形的 ESP32，請先核對 [R32 腳位表](WIRING.zh-TW.md)，再啟用 `#define BOARD_UNO_R32`。各程式開頭附近可修改預設數值。兩塊控制板都透過相對路徑的符號連結共用 [Lift.h](firmware/common/Lift.h)，請保留完整目錄結構。如果在 Windows 上取出程式碼後，符號連結變成純文字檔，請先將共用標頭檔複製到兩個程式資料夾，覆蓋各自的 Lift.h，再開啟 IDE。

網頁儀表板支援 English、ไทย 與繁體中文。Wio 內建字型缺少泰文及繁體中文字形，螢幕維持英文。

Wio 遙控模式透過 Seeed 的 [eRPC 通訊架構](https://wiki.seeedstudio.com/Wio-Terminal-Network-Overview/)使用 Wi-Fi WebSocket。每則訊息可傳送一整行 JSON，並與瀏覽器共用連線端點，省去 Wio 擔任 BLE 中央裝置時的裝置搜尋、通知訂閱和封包重組。這項選擇是為了提高本次實作的可靠性，尚未實測比較兩種無線連線。

## 每半小時工作安排 • ICT（UTC+7）

兩人組可分工負責電子和機構。若有第三人，可負責最後一欄。只有兩人時先用 USB，等抬升功能正常再加上 Wio。

| 開始時間 | 電子 | 機構 | 顯示與測試 |
|---|---|---|---|
| 09:00 | 選擇配置、安裝開發板核心，只接 USB | 盤點材料，量測舵盤與荷重元 | 確認 Wio 的 RTL 韌體及函式庫 |
| 09:30 | 接 NC 開關，燒錄空載模式 | 調整 CAD，開始列印或裁切夾板 | 燒錄 Wio，確認無線基地台 |
| 10:00 | 驗證 ESTOP 和 50 Hz 訊號 | 安裝斷電開關及電容 | 開啟圖表，測試按鍵 |
| 10:30 | 拆下舵盤，讓伺服馬達單獨回中並檢查轉動範圍 | 夾緊固定架，確認間隙 | 測試 STOP 和斷線情況 |
| 11:00 | 斷電後接 HX711 | 安裝固定端與自由端托座 | 接好兩組感測片分壓電路 |
| 11:30 | 還原感測器設定並燒錄 | 對齊抬臂，固定鬆散導線 | 確認感測片原始讀值範圍 |
| 12:00 | 歸零並校正 | 準備已知重量的砝碼 | 比對螢幕和圖表 |
| 12:30 | 檢查重複性與雜訊 | 檢查力臂角度變化 | 設定感測片門檻值 |
| 13:00 | 休息，切斷馬達電源 | 檢查列印件和螺絲 | 保存測試紀錄 |
| 13:30 | 組裝後再確認零點 | 裝上泡棉並支撐玩偶 | 確認警示觸發位置 |
| 14:00 | 空載測試完整行程 | 確認整段弧線皆無干涉 | 觀察角度與施力 |
| 14:30 | 輕載抬肩測試 | 逐步增重至 0.5 kg | 觀察上升與穩定情況 |
| 15:00 | 調低上限，測試超限保護 | 確認能受控下降 | 確認警報與圖表 |
| 15:30 | 測試感測器斷線和急停 | 確認防墜支撐與斷電功能 | 確認重設流程 |
| 16:00 | 確認有足夠餘裕才增重 | 檢查螺絲、發熱和撓曲 | 選測傾斜控制與 BLE |
| 16:30 | 複查校正與上限 | 固定底座，避免接觸夾點 | 排練展示與備用方案 |

## 設定 Arduino IDE 2

在偏好設定的「額外的開發板管理員網址」加入下列網址，每行一個。

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
```

只需安裝所選配置用到的套件。以下列出本次編譯檢查使用的版本。

| 目標 | 開發板管理員與工具選單 | 函式庫管理員 |
|---|---|---|
| ESP32 | Espressif Systems 的 esp32 **2.0.17**，選 ESP32 Dev Module、4 MB、**Huge APP (3MB No OTA/1MB SPIFFS)** | Markus Sattler 的 WebSockets 2.6.1。核心已包含 BLE、WiFi 和 WebServer。 |
| 兩種 Wio 模式 | Seeed SAMD Boards **1.8.6**，選 Seeeduino Wio Terminal，預設 120 MHz | Grove-3-Axis-Digital-Accelerometer-2g-to-16g-LIS3DHTR 1.2.4。核心已包含 Seeed_Arduino_LCD 1.6.0 和 Wire。 |
| 僅 Wio 遙控模式 | 同一套 SAMD 核心，RTL8720 韌體須支援 eRPC | WebSockets 2.6.1、ArduinoJson 6.21.5、Seeed Arduino rpcWiFi 1.1.0 及其相依函式庫 |

本次測試使用的 rpcWiFi 相依函式庫為 Seeed Arduino rpcUnified 2.1.4、Seeed Arduino FS 2.1.5、Seeed Arduino SFUD 2.0.2 和 Seeed_Arduino_mbedtls 3.0.2。若無線模組仍使用出廠韌體，請依上方 Seeed 無線通訊指南更新。獨立模式可略過 RTL 設定。程式已內建 HX711 讀取功能，PWM 使用 ESP32 2.x 的 LEDC 或 Wio D2 的 TC1。無須另外安裝 Servo 或 HX711 函式庫。

1. 從所選程式的資料夾開啟 .ino 檔。設定各項開關，選擇開發板、分割區（如適用）及 USB 序列埠。使用可傳輸資料的 USB 線。先按「驗證」，再按「上傳」。若 ESP32 停在 Connecting，請按住 BOOT 直到開始寫入。若 Wio 需要進入開機載入程式復原模式，請將電源開關快速撥至重設位置兩次，再重新選擇序列埠。
2. 使用無線配置時先啟動 ESP32。在馬達控制板的序列埠監控視窗選擇 **115200、Newline**。使用 Web Serial 前請先關閉監控視窗。開啟序列埠可能使控制板重設，每次重設後請重新確認零點、校正值與上限。
3. 依[接線指南](WIRING.zh-TW.md)接好 NC 接點。開機時若輸入為開路，會鎖定在 ESTOP 並暫停初始 PWM 輸出。先支撐負載，再閉合接點，透過 USB 傳送 **RESET**。運轉中觸發 ESTOP 時會維持當下的脈波寬度。若抬起時感測器斷線，須先恢復有效讀值才能重設。

## 校正與操作

1. 抬臂保持水平、空載，支點須穩固，托座上勿放置物品。確認狀態為 IDLE。歸零前須先收到荷重元的新讀值。完成校正前，施力值為 null。傳送 **TARE**，等待 USB 回報取樣結果（取樣 10 次，10 Hz 時約需一秒）。第一次只做歸零，校正仍未完成。
2. 將已知重量為 500 g 的砝碼放在托座中央，手勿壓住抬臂。讀值穩定後透過 USB 傳送 **CAL 500**。請依實際重量輸入整數公克數。程式將第二組 10 次讀值的平均值與空載值相減，算出每公克對應的帶正負號計數值。兩點差距小於 100 個計數時，校正會被拒絕。確認出現 `ready` 且讀值約為 +500 g。若未成功，請檢查 E/A 接線、激勵電源、訊號是否飽和，以及力是否確實傳到荷重元。
3. 移除砝碼，確認讀值接近零，再用另一個已知重量複測。在 IDLE 執行 TARE 會更新零點並保留換算比例。校正值與上限都存於 RAM，每次重新開機後須重做兩點校正。切勿帶載歸零。
4. 設定 **LIMIT 1200**，或使用經過測試的較低上限。可輸入 1–5000 的整數，單位為 g。預設 1200 g 僅供展示，未經安全認證。施力值以帶正負號的公克力當量表示，正負方向皆依絕對值判定。達到或超過上限時禁止 UP。若在上升或保持位置時超限，控制器會進入 LIMIT_STOP，停留 400 ms 後下降。須回到原點且施力降至上限的 90% 以下，才會解除 UP 鎖定。先確認路徑暢通，並確認下降確實能減輕接觸力。
5. **UP** 會逐漸加速至標稱 45° 的目標位置，**DOWN** 回到 0°。**STOP** 維持目前指定的位置，超限自動保護優先。加速度為 30°/s²，最高速度 16°/s，自動下降時為 12°/s。1500–1950 µs 的換算假設每度為 10 µs，請實測方向與行程。遙測角度為命令值，沒有編碼器回授。
6. Wio 頂部按鍵 C 傳送 UP，B 傳送 STOP，A 傳送 DOWN。長條圖約在上限的 70% 時由綠轉橘黃，90% 時轉紅。進入 LIMIT_STOP 時蜂鳴器會響。任一感測片的原始讀值超過 1700（滿刻度 4095）便顯示 **wrong hold**，提醒施力位置錯誤。依實測值調整 Wio 程式中的 WRONG 和 HTML 對應門檻。若 LIS3DHTR 有回應，將 Wio 放平並按下五向開關中央，即可切換傾斜控制。Y 軸讀值的絕對值超過 0.15 g 時，會傳送帶正負號的 JOG 百分比，依傾斜程度控制速度。放平即停止。按頂部任一鍵可離開傾斜模式。先空載確認方向。

## 連線與通訊協定

- **手機或筆電** — 連上 `DollLift`，密碼為 `liftbench26`。即使顯示無網際網路，仍請保持連線。以一般 HTTP（非 HTTPS）開啟 [ESP32 網頁](http://192.168.4.1/)，點選 Wi-Fi。WebSocket 位址為 `ws://192.168.4.1:81/`。無須外部資源或建置步驟。修改 web/index.html 後，請執行 `sh web/embed.sh` 更新內嵌的 Page.h，再重新燒錄 ESP32。
- **USB** — 使用支援 Web Serial 的桌面版 Chromium 在本機開啟 web/index.html，或透過 localhost 提供 web/ 目錄。點選 USB，選擇馬達控制板。展開設定區即可歸零、校正和設定上限。RESET 請透過序列埠監控視窗傳送。Wio 獨立模式僅支援 USB 連線。
- **BLE** — 使用 Nordic UART 用戶端連上 DollLift。服務 UUID 為 `6e400001-b5a3-f393-e0a9-e50e24dcca9e`，寫入 RX 時第一組末四碼為 0002，訂閱 TX 時為 0003。每次 BLE 寫入或每個 WebSocket 文字訊框傳送一條完整短命令，結尾可加換行。每筆通知最多 20 位元組，須依序串接至 LF。USB 使用 LF，前面可加 CR。命令皆為大寫。USB 中以 # 開頭的訊息為診斷資訊。
- **控制權** — 每次只由一人操作。連上基地台的用戶端與附近的 BLE 用戶端都可以下達動作命令。與其他團隊共用場地時，請同步修改兩份程式內的基地台名稱與密碼。UP 和 DOWN 在斷線後仍會繼續執行。只有 JOG 會在 350 ms 後逾時停止。畫面停止更新時，請勿依賴螢幕按鍵停機。實體斷電開關須隨手可及。
- **遙測** — 目標更新率為 20 Hz。時間為開機後經過的毫秒數，感測片為 12 位元原始值，施力值以公克表示或為 null。停用感測片時讀值為零。網路傳輸受阻時只保留最新一筆資料。實際無線傳輸率與感測器更新率可能較低。

```json
{"t":12550,"state":"RAISING","angle":18.4,"force_g":530,"fsr_l":310,"fsr_r":221,"limit_g":1200}
```

## 工作台驗收清單

- [ ] 核對所選馬達電源的電壓、極性、電容條紋方向、斷電開關和共地，確認馬達電流不經過控制板。另設支撐承托負載。
- [ ] 拔除馬達，用邏輯分析儀檢查 PWM，確認週期為 20 ms，並檢查回中與行程對應的脈波，包含 Wio 蜂鳴器響起時。動作中斷開 NC 接點，確認進入 ESTOP，解除急停後不會自行重啟。
- [ ] 空載測試兩端位置和 STOP。檢查轉向、緩啟動、荷重元懸空區、機構間隙與螺絲。加載前重新啟用荷重元。
- [ ] 用兩個已知重量檢查讀值及回零情況，確認馬達是否造成雜訊。拔除馬達後，在上升過程中模擬 DOUT 斷線，確認進入 ESTOP。斷電後再恢復接線。
- [ ] 分別按壓左右感測片，確認圖表曲線和警示正確。逐一測試 USB、WebSocket 和 BLE 命令，以及 Wio 重新連線、資料逾時畫面及傾斜控制逾時停止。
- [ ] 使用另有支撐的輕負載，在 HOLD 狀態將 LIMIT 調到目前讀值以下。確認 LIMIT_STOP、警報、自動下降、禁止上升及解除鎖定的流程。恢復選定的上限。切勿以手伸入夾點測試。
- [ ] 重複進行短時間抬升。若出現發熱、異常嗡鳴、過度撓曲、感測器漂移或控制板重設，請立即停止。若有疑慮，可關閉馬達電源，只展示感測功能。

## 重現檢查結果

安裝上述開發板核心和函式庫後，在 robot/ 目錄執行下列命令。編譯空載版本時，請在同一個 compiler.cpp.extra_flags 設定值加入 `-DUSE_CELL=0 -DUSE_PADS=0`。同時編譯不同版本時，請指定不同的建置目錄。

```sh
arduino-cli compile -b esp32:esp32:esp32:PartitionScheme=huge_app firmware/lift_esp32
arduino-cli compile -b esp32:esp32:esp32:PartitionScheme=huge_app --build-property 'compiler.cpp.extra_flags=-DBOARD_UNO_R32' firmware/lift_esp32
arduino-cli compile -b Seeeduino:samd:seeed_wio_terminal firmware/wio_display
arduino-cli compile -b Seeeduino:samd:seeed_wio_terminal --build-property 'compiler.cpp.extra_flags=-DSTANDALONE=1' firmware/wio_display
g++ -std=c++17 -Itests tests/control.cpp -o /tmp/lift-test && /tmp/lift-test
```

Arduino CLI 1.6.0 已成功編譯 ESP32 的一般版、BOARD_UNO_R32 版及空載版，以及 Wio 遙控版、Wio 獨立模式的一般版和空載版。主機測試模擬 GPIO、時間與 HX711 資料。Chromium 測試使用模擬的 WebSocket 和 Web Serial。OpenSCAD 已匯出三個實體模型。**測試時未連接任何開發板。** 實際燒錄、時序、供電、無線通訊共存、螢幕、傾斜控制、蜂鳴器、校正精度、機構配合、扭力及停止動作，都需在工作台依上述清單驗證。
