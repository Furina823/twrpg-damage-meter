TWRPG Damage Meter  -  version v1.1.2 (2026-12-28)
===============================================
Shows who did how much damage on the end-game bosses of TWRPG (Duke, Gaia, Arcane Construct, Styrix,
Kamael) and why it was that high. Also works on the Training Dummy.

What you need
  - Windows and Warcraft III 1.28.5
  - the map TWRPG 0.78g, 0.79a, 0.79b or 0.79c
  - Chrome or Edge (every Windows has Edge)
  Warcraft III Reforged does not work.

Install (once)
  1. Close Warcraft III.
  2. Open your Warcraft III folder: the one with Game.dll in it.
     No idea where it is? Right-click your Warcraft III shortcut, "Open file location".
     Is it inside "C:\Program Files"? Then copy the whole folder to C:\Games\Warcraft III first and play
     from there: browsers refuse to open folders in "Program Files".
  3. Copy TWRPGBossDamage.mix into that folder. If an older TWRPGBossDamage .mix is there, delete the old
     one: only one may be there.
  4. Put TWRPG_Damage_Meter.html anywhere you like, for example on the Desktop.
  5. Start Warcraft III. The recorder makes its own folder, Warcraft III\TWRPGBossDamage.

Connect the page (once)
  1. Open TWRPG_Damage_Meter.html with Chrome or Edge.
  2. Click "Open folder..." and choose your Warcraft III folder.
  3. The browser asks if the page may view the files: allow it. If it offers "Allow on every visit", take it.

Try it on the Training Dummy
  1. Start TWRPG and load your hero.
  2. Hit the Training Dummy for a few seconds and look at the page: your damage is there, live.
  3. 10 seconds after your last hit the session is finished. Dummy sessions are never saved.
  If you see your damage, everything works. Boss fights are recorded by themselves.

Using the page
  - Recent games are on the left, the list of sections on the right. "?" beside a title explains it.
  - Click a phase (or two points on the graph) to see only that part of the fight, in every section.
  - Damage breakdown: click a player for their skills and items.
  - Damage composition: how much came from equipment, from yourself, from teammates' buffs and from
    debuffs on the boss.
  - Buffs: choose a hero to see when each buff was on and what it was worth, or "Whole team" for who
    helped whom. Debuffs on the boss: the same for debuffs.
  - Two heroes of the same class are numbered: Lightseeker 1, Lightseeker 2.
  - Top right: English / Chinese, light / dark, and "Notes" with the details.

Don't want any history?
  Under the list of recent games click "Save fights: Off". Then nothing is kept: no history, no report.
  You still see the fights live, until you close Warcraft III. "Clear all history" beside it deletes what
  was saved before.
  Without the page: open Warcraft III\TWRPGBossDamage\TWRPG_BossDamage_settings.txt with Notepad and set
  SaveHistory=0. The recorder makes this file when Warcraft starts.

If something doesn't work
  - "it contains system files" when choosing the folder: Warcraft III is in "Program Files", see Install 2.
  - No folder TWRPGBossDamage after starting the game: the .mix was not loaded. Is it beside Game.dll? Is it
    Warcraft III 1.28.5 (right-click Game.dll, Properties, Details)? Did your antivirus remove it?
  - "waiting for a game": all is well, it goes on when a map has loaded.
  - "an old Warcraft is still running": a Warcraft you closed is still in the background. The new game is
    recorded all the same. To end it: Task Manager, the older Warcraft III, End task.
  - "waiting for the recorder's file": wrong folder, or the .mix isn't running.
  - "the browser took back the access": click anywhere on the page.
  - Your antivirus warns: the file has no signature and hooks into the game. Don't switch the antivirus off.
    Compare the checksum on the download page, or build the file yourself from the source.

Update or remove
  Close Warcraft III and replace the .mix and the page. To remove it, delete the .mix, the page and the
  folder Warcraft III\TWRPGBossDamage. Nothing else is left behind.

Good to know
  - Only you see the meter, but it records everybody's damage. The files hold the names of the people you
    played with: ask them before you share a picture or a file.
  - It never changes the game or the map and connects to nothing. How it works is in NOTES.txt.
  - Unofficial, made by a player. Whether you may use it on a platform is up to that platform's rules.


TWRPG 傷害統計  -  版本 v1.1.2（2026-12-28）
=========================================
顯示 TWRPG 終局首領（爵、土、馬、判官、大天使）戰鬥中每個人打了多少傷害，以及為什麼這麼高。也可用在訓練木樁。

需要什麼
  - Windows 和 Warcraft III 1.28.5
  - 地圖 TWRPG 0.78g、0.79a、0.79b 或 0.79c
  - Chrome 或 Edge（Windows 內建 Edge）
  不支援 Warcraft III 重製版（Reforged）。

安裝（只需一次）
  1. 關閉魔獸。
  2. 打開 Warcraft III 資料夾：裡面有 Game.dll 的那一個。
     不知道在哪？在魔獸捷徑上按右鍵 →「開啟檔案位置」。
     如果它在「C:\Program Files」裡，請先把整個資料夾複製到 C:\Games\Warcraft III，以後從那裡遊玩：
     瀏覽器不允許開啟「Program Files」裡的資料夾。
  3. 把 TWRPGBossDamage.mix 複製到那個資料夾。如果已有舊的 TWRPGBossDamage .mix，請刪除舊的：只能有一個。
  4. 把 TWRPG_Damage_Meter.html 放在任何地方，例如桌面。
  5. 啟動魔獸。記錄器會建立自己的資料夾 Warcraft III\TWRPGBossDamage。

連接頁面（只需一次）
  1. 用 Chrome 或 Edge 打開 TWRPG_Damage_Meter.html。
  2. 點「開啟資料夾…」，選擇 Warcraft III 資料夾。
  3. 瀏覽器會詢問是否允許檢視檔案，請允許。如果出現「每次造訪時都允許」，請選它。

用訓練木樁試試看
  1. 開始 TWRPG，讀取你的英雄。
  2. 打訓練木樁幾秒，再看頁面：你的傷害會即時出現。
  3. 最後一次攻擊後 10 秒，這次練習結束。木樁練習從不保存。
  看得到傷害就表示一切正常。首領戰會自動記錄。

使用頁面
  - 左邊是最近遊戲，右邊是區塊目錄。標題旁的「?」有說明。
  - 點一個階段（或在圖上點兩下），整個頁面就只看那一段。
  - 傷害分解：點擊玩家可看技能和物品。
  - 傷害構成：多少來自裝備、自己、隊友的 Buff 和首領身上的 Debuff。
  - Buff：選一位英雄，看每個 Buff 什麼時候在身上、值多少傷害；選「全隊」看誰幫了誰。首領身上的 Debuff 也一樣。
  - 同一局有相同職業時會加上編號：逐光 1、逐光 2。
  - 右上角：中文／英文、淺色／深色，以及有詳細說明的「說明」。

不想保存任何記錄？
  在最近遊戲列表下方點「保存戰鬥：關」。這樣就不會保存任何東西：沒有歷史，也沒有報告。
  戰鬥仍會即時顯示，直到你關閉魔獸。旁邊的「清除全部記錄」會刪除之前保存的內容。
  不用頁面也可以：用記事本打開 Warcraft III\TWRPGBossDamage\TWRPG_BossDamage_settings.txt，
  把 SaveHistory 改成 0。這個檔案在魔獸啟動時由記錄器建立。

遇到問題
  - 選資料夾時出現「包含系統檔案」：魔獸放在「Program Files」裡，請看安裝第 2 步。
  - 啟動遊戲後沒有 TWRPGBossDamage 資料夾：.mix 沒有載入。它在 Game.dll 旁邊嗎？版本是 1.28.5 嗎
   （在 Game.dll 上按右鍵 → 內容 → 詳細資料）？是不是被防毒軟體刪除了？
  - 「等待開局」：一切正常，地圖載入後會自動繼續。
  - 「舊的魔獸還在執行」：之前關掉的魔獸還在背景中，新的一局仍會正常記錄。要結束它：工作管理員 → 較舊的
    Warcraft III → 結束工作。
  - 「等待記錄器的檔案」：選錯資料夾，或 .mix 沒有運行。
  - 「瀏覽器收回了資料夾的權限」：在頁面任意位置點一下。
  - 防毒軟體警告：檔案沒有數位簽章，而且會掛鉤遊戲。請不要關閉防毒軟體，可以比對下載頁面上的校驗碼，
    或用原始碼自己編譯。

更新或移除
  關閉魔獸，換掉 .mix 和頁面即可。要移除時，刪除 .mix、頁面和 Warcraft III\TWRPGBossDamage 資料夾，不會留下其他東西。

請注意
  - 只有你看得到統計，但它會記錄所有人的傷害。檔案裡有同場玩家的名字，分享圖片或檔案前請先徵求同意。
  - 它不會改變遊戲或地圖，也不連接網路。運作方式寫在 NOTES.txt。
  - 玩家製作的非官方工具。能否在某個平台使用，以該平台的規定為準。
