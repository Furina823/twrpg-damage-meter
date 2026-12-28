# TWRPG 傷害統計

顯示 **TWRPG**（Warcraft III 1.28.5）終局首領戰中每個人打了多少傷害，以及**為什麼**這麼高：哪件裝備、誰的 Buff、哪個 Debuff、在什麼時候。

[English](README.md) · [新手教學](docs/GUIDE.zh-TW.md) · [運作方式（英文）](docs/HOW-IT-WORKS.md)

**[在瀏覽器裡直接試用](https://furina823.github.io/twrpg-damage-meter/)**：一場錄好的大天使戰鬥，不需要安裝。

![顯示一場大天使戰鬥的統計頁面](docs/images/meter.zh-TW.png)

## 兩個部分

| | |
|---|---|
| `TWRPGBossDamage.mix` | **記錄器**。放進 Warcraft III 資料夾，記錄首領戰 |
| `TWRPG_Damage_Meter.html` | **頁面**。用 Chrome 或 Edge 打開，即時顯示進行中的戰鬥和已保存的戰鬥 |

兩者都不需要網路，也不會上傳任何東西。

## 快速開始

1. 從 [Releases](../../releases/latest) 下載 `TWRPGBossDamage_v1.1.2.zip` 並解壓縮。
2. 關閉魔獸，把 `TWRPGBossDamage.mix` 複製到 Warcraft III 資料夾（裡面有 `Game.dll` 的那一個）。
3. 啟動魔獸，再用 Chrome 或 Edge 打開 `TWRPG_Damage_Meter.html`，點**開啟資料夾…**，選擇 Warcraft III 資料夾。
4. 打一下訓練木樁，傷害就會出現在頁面上。

第一次弄這種東西？[新手教學](docs/GUIDE.zh-TW.md)會一步一步說明，也有常見問題的解決方法。

**不想保存任何記錄？** 在最近遊戲下方點**保存戰鬥：關**。戰鬥只會即時顯示，不會留下任何東西。

## 完整頁面

一場戰鬥在頁面上的全部內容，從上到下。點圖片可看原始大小；[教學](docs/GUIDE.zh-TW.md)會逐個區塊說明。

[![完整頁面：總覽、玩家傷害、階段傷害、傷害曲線、傷害分解、傷害構成、裝備、Buff 和 Debuff](docs/images/full.zh-TW.png)](docs/images/full.zh-TW.png)

所有圖片中的玩家和職業都已匿名（*Player 4*、*輸出 1*、*輔助 1*）。實際頁面會顯示真正的名字。

## 給管理員和開發者

[互動頁面](https://furina823.github.io/twrpg-damage-meter/)說明所有細節：可試用的真實戰鬥、一次攻擊的完整過程、它在遊戲裡碰到的每個位置、寫入的檔案、檢查 `.mix` 的工具、限制和記憶體用量。右上角可切換中文。也可離線使用：發佈頁面附有 `How_it_works.html`。

重點：

- 記錄器**確實會掛鉤（hook）遊戲函式**：共八個位置，只在執行中的遊戲記憶體裡。每次都用相同的數值呼叫原函式。
- 其餘都只是**讀取**：單位、裝備、地圖腳本的變數。
- 從不改變遊戲、地圖或玩家之間共用的任何東西；不連接網路、不按鍵、不顯示隱藏單位，也不隱藏自己。
- 原始碼在 [`src/recorder`](src/recorder)，可以編譯出與發佈版本完全相同的檔案。

## 限制

- 只支援 Warcraft III **1.28.5**（Game.dll 1.28.5.7680）。不支援重製版和其他版本，在那些版本會自動停用。
- 支援 **TWRPG 0.78g、0.79a、0.79b 和 0.79c**，會自動辨識地圖。0.79b 已經記錄過首領戰，0.79a 和 0.79c 還沒有。更新的地圖需要新版的記錄器；在那之前不會顯示技能、物品和 Buff。
- 記錄爵、土、馬、判官、大天使和訓練木樁。
- 即時連接需要電腦上的 Chrome、Edge 或其他 Chromium 瀏覽器。
- 魔獸不能放在 `C:\Program Files`：瀏覽器不允許開啟裡面的資料夾。

## 授權

[MIT](LICENSE)：可以自由使用、修改和分享，只要保留授權文字。授權範圍是這個專案的程式碼、頁面和文字。TWRPG 的名稱、文字和公式屬於其作者，Warcraft III 屬於 Blizzard Entertainment。

## 隱私

它會記錄同場所有人的傷害，檔案裡有他們的名字。分享圖片或檔案前請先徵求同意，或用 [`tools/anonymise.py`](tools/anonymise.py) 換掉名字。這裡的範例戰鬥就是這樣處理的。

---

玩家製作的非官方工具，與 Blizzard Entertainment 和 TWRPG 作者無關。能否在某個平台使用，以該平台的規定為準。
