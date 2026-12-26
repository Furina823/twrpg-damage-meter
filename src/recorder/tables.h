// tables taken over from v16 (generated once; edit by hand if the map changes)
static const char kIni[] =
"; TWRPG boss phases for TWRPGBossDamage.mix\r\n"
"; Lives = how many lives the boss has (the kill counts when the last one dies).\r\n"
"; LifeN = the phases of that life, in order, as  Name:EndsAtHP%  separated by commas.\r\n"
";   A hit belongs to the first phase whose end HP% is below the boss's HP% before the hit.\r\n"
";   The last phase of a life should end at 0.\r\n"
"; Edit and restart Warcraft III to apply.\r\n"
"; Types = the boss's unit types (4-letter codes); its later forms or lives go here too.\r\n"
"; AddN  = Name:types  - other units in the fight; each gets its own damage record,\r\n"
";         separate from the boss (e.g. Add1=Sacred Guardian:h0AD).\r\n"
";   Phases only move forward within a life, so a small heal back over a boundary is fine.\r\n"
"\r\n"
"; LifeNTypes = (optional) the unit type(s) that are life N. When set, the boss only\r\n"
";         changes life when such a unit is hit (HP refills and deaths are ignored).\r\n"
"\r\n"
"; [Options] ShowDealt=1 adds a \"Map dmg\" column to the report: the map's own damage number,\r\n"
";   what its Power Recorder adds up (before the boss's armor, incl. overkill). The main\r\n"
";   Damage column is HP actually taken off the boss. 0 = hide the Map dmg column.\r\n"
"\r\n"
"; [Options] SaveHistory=0 keeps nothing: no history file, no text report, and the fights shown\r\n"
";   by the page are gone when Warcraft closes. 1 = every fight is saved. Works at once.\r\n"
"\r\n"
"[File]\r\n"
"Version=12\r\n"
"\r\n"
"[Options]\r\n"
"ShowDealt=0\r\n"
"SaveHistory=1\r\n"
"\r\n"
"[Styrix]\r\n"
"Types=h0A1,h0A2\r\n"
"Add1=Soul Lantern:h0A3\r\n"
"Add2=Evil Soul:h0A4\r\n"
"Life1Types=h0A1\r\n"
"Life2Types=h0A2\r\n"
"Lives=2\r\n"
"Life1=Start:90,After lantern:60,After fog:0\r\n"
"Life2=2nd life:0\r\n"
"\r\n"
"[Duke Lazarus]\r\n"
"Types=h08K,h08L\r\n"
"Add1=Blood Baron:h08M\r\n"
"Add2=Servant of Blood:h08P\r\n"
"Add3=Vampiric Monstrosity:h08Q\r\n"
"Add4=Spike:h08R\r\n"
"Lives=1\r\n"
"Life1=Start:90,Blood Baron Phase:75,Servant of Blood Phase:50,Vampiric Phase:30,End:0\r\n"
"\r\n"
"[Gaia]\r\n"
"Types=h09B\r\n"
"Add1=Large Spirit Bomb:h09G\r\n"
"Add2=Spirit Bomb:h09F\r\n"
"Add3=Life Sucker:h09D\r\n"
"Add4=Venom Spitter:h09C\r\n"
"Lives=1\r\n"
"Life1=Start:80,After Lift:50,After Mini game:20,2nd Lift:mana,End:0\r\n"
"\r\n"
"[Arcane Construct]\r\n"
"Types=h09V\r\n"
"Add1=Orb of Purification:h09W\r\n"
"Lives=1\r\n"
"Life1=Start:40,Last Phase:0\r\n"
"\r\n"
"[Kamael]\r\n"
"Types=h0AB,h0AG\r\n"
"Add1=Sacred Guardian:h0AD\r\n"
"Add2=Sword of Judgment:h0AF,h0AH\r\n"
"Lives=2\r\n"
"Life1=Start:80,Angel Spawn:50,After Get Rune:10\r\n"
"Life2=2nd Life:50,After Sword:0\r\n";
// item version chains: base item = later versions
static const char kChain[] =
"brag=dust\n"
"gomn=rres\n"
"I005=I0CM,flag\n"
"I00R=I0NR,frhg,fwss,gemt,hslv,tcas,tfar\n"
"I00U=I011,I01E\n"
"I00W=I0JF,rspd,schl\n"
"I00Z=I012\n"
"I015=hcun,pams\n"
"I017=I0L9\n"
"I01J=I0NB,esaz\n"
"I01L=I0N4,bspd,sor9,tkno\n"
"I01N=I0NO\n"
"I01P=I00G\n"
"I01R=I0JR\n"
"I01S=I0DN,I0OG\n"
"I01T=I06H,I0IR,I0ON,tint\n"
"I01V=I0D7,I0DZ,I0NA\n"
"I01Y=I00F,I0IP\n"
"I026=I0NS,I0NT\n"
"I02I=I0BG\n"
"I02J=I0IL,I0NJ\n"
"I02R=I0LU,tmsc\n"
"I02T=I002,I02D,I02E,I02S,I0FU,I0FV,I0FW,I0FX,I0FY,I0FZ,I0G0,I0G1,I0G2,I0G3,I0G4,I0G5,I0G6,I0G7,I0G8,I0G9,I0GA,I0GT,I0GU,I0GV,I0GW,I0M7,I0M8,I0M9,I0MA,I0MB,I0MC,I0MD,I0QH\n"
"I02X=I019\n"
"I03A=I0BE,I0D8,asbl\n"
"I05E=fgrd\n"
"I078=I0NQ\n"
"I079=I0E3,I0N9\n"
"I07D=I0B5,I0OK,glsk\n"
"I09C=I0OL\n"
"I09F=I0JU,I0JV,I0OW\n"
"I0A2=I0JW\n"
"I0A5=I0OC,uflg\n"
"I0AL=odef,rej6,tpow\n"
"I0AW=I0N5\n"
"I0B8=I0IS,ches,rump\n"
"I0BF=I0M1,ram4,rej5,sksh\n"
"I0D9=rat9\n"
"I0EE=I00X,ram3\n"
"I0EX=I0NN\n"
"I0FL=I0FK\n"
"I0FP=afac,cnhn\n"
"I0JB=guvi\n"
"I0JY=kybl,rde4\n"
"I0JZ=sclp\n"
"I0K0=I0FM\n"
"I0LG=I0F7,I0FN,I0FO,I0IK,I0N0,I0N6,silk\n"
"I0LJ=arsc\n"
"I0N3=sor5\n"
"I0N4=sor9\n"
"I0N8=skul,tsct\n"
"I0NI=I0B2,I0DQ\n"
"I0NN=oflg\n"
"I0NP=I0EG\n"
"I0OG=I0DN,lhst\n"
"I0OH=vamp\n"
"I0OI=bzbe\n"
"I0P6=I0J7,I0J8,I0PO\n"
"I0P9=I0DH,I0DI\n"
"I0PA=I0DI,I0P9\n"
"I0PP=I0AN,I0IB\n"
"I0QI=I0Q4,srbd\n"
"clsd=I06D\n"
"dust=brag\n"
"engs=I0C9,I0LT,hbth,phlt\n"
"flag=I0CM\n"
"gcel=crys\n"
"gfor=I0DT\n"
"lhst=I0AV\n"
"pams=I0BR\n"
"rres=gomn\n"
"rump=ches\n"
"sbch=I08X\n"
"shhn=cnob\n"
"sor7=sor6\n"
"tsct=skul\n"
"wtlg=I0AE\n";
// map function -> the item it belongs to (sorted by name)
struct FnItem { const char* fn; char item[5]; };
static const FnItem kFn[] = {
{"A20","I01L"}, {"A28","I07F"}, {"A3A","I030"}, {"A3R","I00L"}, {"A3c","I0LB"}, {"AW7","I0RU"}, {"AWx","I0FD"}, {"AWy","I0FD"},
{"Am7","I0GB"}, {"AnL","I022"}, {"BMt","I0H6"}, {"BNH","I0RU"}, {"BNg","I0P6"}, {"BO2","I09K"}, {"BOC","I0DO"}, {"BOD","I0EY"},
{"BOE","I02Y"}, {"BOG","I0RK"}, {"BON","I018"}, {"BOb","engs"}, {"BOg","I0AX"}, {"BOh","I07C"}, {"BOi","I0ON"}, {"BOj","I0ON"},
{"BPb","I00Z"}, {"BPc","I0EE"}, {"BPe","I03G"}, {"Bq6","I0H6"}, {"Bsq","I01X"}, {"Bsr","I01A"}, {"Bt2","I0KT"}, {"BtI","pinv"},
{"BtJ","I09C"}, {"BtK","I09C"}, {"BtN","I01Y"}, {"BtO","I01P"}, {"BtP","I02X"}, {"BtY","I03Y"}, {"Btl","I05E"}, {"Btn","I0LM"},
{"Btr","I04H"}, {"Bts","I04H"}, {"Bty","I078"}, {"BuI","I0FD"}, {"Buq","I00W"}, {"Bur","I0NP"}, {"Bus","I010"}, {"Buu","I032"},
{"BvF","I015"}, {"BvG","I07F"}, {"BvH","I02A"}, {"BvM","I01V"}, {"BvN","I01V"}, {"BvO","I07C"}, {"BvQ","I0ET"}, {"BvR","I030"},
{"BwE","ssan"}, {"BwF","I02I"}, {"BwG","I0DX"}, {"BwH","I0E0"}, {"BwT","I04X"}, {"Bwj","I04U"}, {"Bx0","I0PT"}, {"Bx1","I0PS"},
{"Bx2","I0QC"}, {"Bx3","I0MU"}, {"Bx4","I0L3"}, {"Bx5","I03Q"}, {"Bx6","I0QK"}, {"Bx7","I000"}, {"Bx8","I0JN"}, {"Bx9","I0RI"},
{"Bxd","I01L"}, {"Bxe","I0N9"}, {"Bxf","I079"}, {"Bxg","I01S"}, {"Bxh","I00F"}, {"Bxi","sor8"}, {"Bxj","I0OF"}, {"Bxk","I0P8"},
{"Bxl","I00Q"}, {"Bxm","I0EY"}, {"Bxn","I01J"}, {"Bxo","evtl"}, {"Bxp","I0P6"}, {"Bxr","I00J"}, {"Bxs","I02H"}, {"Bxt","oflg"},
{"ByA","I0QL"}, {"ByV","I0GB"}, {"ByZ","I04X"}, {"CR1","I0H6"}, {"CTk","shhn"}, {"CU9","I092"}, {"CUV","I03S"}, {"CUW","I01A"},
{"CUX","I02C"}, {"CUY","I02C"}, {"CV0","I02F"}, {"CVA","I0BT"}, {"CVB","crdt"}, {"CVC","rots"}, {"CVD","I0JZ"}, {"CVE","I0EF"},
{"CVG","I03A"}, {"CVH","dust"}, {"CVI","I031"}, {"CVJ","I0P6"}, {"CVK","I0P6"}, {"CVL","mlst"}, {"CVN","I00V"}, {"CVO","I0DR"},
{"CVS","I0CR"}, {"CVT","sbch"}, {"CVU","clsd"}, {"CVV","oslo"}, {"CVW","I01S"}, {"CVX","rat9"}, {"CVY","scul"}, {"CVa","I0J6"},
{"CVb","I0J6"}, {"CVc","I017"}, {"CVd","I02J"}, {"CVe","I02J"}, {"CVf","I0NH"}, {"CVg","I0OD"}, {"CVh","I01Y"}, {"CVi","I027"},
{"CVj","I02X"}, {"CVk","I02X"}, {"CVl","I02X"}, {"CVm","I0CT"}, {"CVn","I018"}, {"CVo","I0EY"}, {"CVp","I0EY"}, {"CVq","I09F"},
{"CVr","I09F"}, {"CVs","I02Y"}, {"CVt","I02Y"}, {"CVu","I02Y"}, {"CVv","I02Y"}, {"CVw","I01W"}, {"CVx","I01W"}, {"CVy","I01W"},
{"CVz","I01W"}, {"CWU","I0PA"}, {"CWd","I05E"}, {"CWe","rde2"}, {"CWf","rde2"}, {"CWg","tkno"}, {"CWh","I0AW"}, {"CWi","I01L"},
{"CWj","I0CA"}, {"CWk","shea"}, {"CWl","I01I"}, {"CWm","I0LM"}, {"CWn","I0LM"}, {"CWw","I01L"}, {"CX5","I0QI"}, {"CXI","I01J"},
{"CY8","I015"}, {"CY9","I0OS"}, {"CYT","I005"}, {"CYW","dsum"}, {"CYX","I00W"}, {"CYY","I00W"}, {"CYZ","I00W"}, {"CYa","I01N"},
{"CYb","I0OJ"}, {"CYc","I012"}, {"CYd","I0A2"}, {"CYe","I076"}, {"CYf","I010"}, {"CYg","I010"}, {"CYh","I00Z"}, {"CYi","I02H"},
{"CYj","I02H"}, {"CYv","I0RT"}, {"CZA","I0LJ"}, {"CZB","I0LJ"}, {"CZD","I020"}, {"CZE","I020"}, {"CZF","I022"}, {"CZJ","I0CF"},
{"CZO","pnvu"}, {"CZP","I0DY"}, {"CZQ","I01V"}, {"CZS","I0NB"}, {"CZT","I0AX"}, {"CZU","I01J"}, {"CZV","I095"}, {"CZW","I01Q"},
{"CZX","I01Q"}, {"CZY","I0ON"}, {"CZb","I030"}, {"CZy","I0PA"}, {"Cae","I0AL"}, {"Caf","rlif"}, {"Cag","rlif"}, {"Cah","I0BD"},
{"Cai","I0BD"}, {"Caj","I0BD"}, {"Cak","I02R"}, {"Cal","I02R"}, {"Cb3","I04X"}, {"Cb8","woms"}, {"CbX","I04X"}, {"CbY","I0LG"},
{"CbZ","I0LG"}, {"Cba","I02I"}, {"Cbb","I02I"}, {"Cbc","I09K"}, {"Cbd","I09K"}, {"Cbe","I0DX"}, {"Cbf","I0E0"}, {"Cbq","I04X"},
{"Cbx","I04V"}, {"CcC","I04U"}, {"CcD","I04V"}, {"CcJ","I0JI"}, {"CcL","I04U"}, {"Ccc","I04U"}, {"Cce","I04U"}, {"Cd0","I01Z"},
{"Cd3","ram2"}, {"Cd7","I0DA"}, {"Cd8","I0DA"}, {"Cd9","I02K"}, {"Cdj","kpin"}, {"Cdk","rat3"}, {"Cdl","arsh"}, {"Cdm","I0N4"},
{"Cdn","shas"}, {"Cdo","I0MY"}, {"Cdp","I0N8"}, {"Cdq","I09K"}, {"Cdr","kybl"}, {"Cds","kybl"}, {"Cdt","I0JY"}, {"Cdu","I0E3"},
{"Cdx","shea"}, {"Cdy","I02R"}, {"Cdz","I00R"}, {"Ce6","I0LG"}, {"Ce8","I0N8"}, {"CeA","I02K"}, {"CeB","I01J"}, {"CeC","I01V"},
{"CeD","tpow"}, {"CeE","ocor"}, {"CeF","I00J"}, {"CeG","I01X"}, {"CeH","I0EX"}, {"CeL","fgfh"}, {"CeM","fgfh"}, {"CeZ","I0PS"},
{"Cea","I0PS"}, {"Ceb","I0QC"}, {"Cec","I0QC"}, {"Ced","I0PI"}, {"Cee","I0RB"}, {"Cef","I0RB"}, {"Ceg","I03G"}, {"Cel","I0PU"},
{"Cem","I001"}, {"CfF","I01L"}, {"Cfh","I0GB"}, {"Cfo","I04V"}, {"Cfp","I04U"}, {"Cfq","I04U"}, {"Cfr","I04X"}, {"Cft","I04V"},
{"Cfu","I04X"}, {"CgO","I0SA"}, {"DFN","I0S2"}, {"DFl","I0I8"}, {"DGf","I0H6"}, {"DGt","I0H6"}, {"DGu","I0H6"}, {"DGv","I0H6"},
{"DIG","I0H6"}, {"DId","I0RU"}, {"DJ9","I03S"}, {"DJK","I0GP"}, {"DJv","I0PX"}, {"DKS","I0PR"}, {"DLe","I03S"}, {"DLf","I03S"},
{"DLg","I01X"}, {"DLh","I023"}, {"DLi","I023"}, {"DLj","I01A"}, {"DLk","I01A"}, {"DLl","I024"}, {"DLm","I037"}, {"DLp","rin1"},
{"DLs","rin1"}, {"DM1","I03A"}, {"DM2","dust"}, {"DM3","dust"}, {"DM4","dust"}, {"DM5","pinv"}, {"DM6","pinv"}, {"DM8","I031"},
{"DM9","I0JS"}, {"DMF","I0P4"}, {"DMZ","I0HJ"}, {"DMa","I0KV"}, {"DMt","I092"}, {"DMv","I0BT"}, {"DMw","crdt"}, {"DMx","rots"},
{"DMy","I0JZ"}, {"DN0","I01P"}, {"DN1","I01P"}, {"DN2","I01P"}, {"DN3","I027"}, {"DN4","I02X"}, {"DN5","I02X"}, {"DN6","I02X"},
{"DN7","I02X"}, {"DN8","I0CT"}, {"DN9","I0CT"}, {"DNA","I0JS"}, {"DNB","I0CH"}, {"DND","I09C"}, {"DNE","I09C"}, {"DNF","I09C"},
{"DNG","I0P6"}, {"DNH","I0P6"}, {"DNI","I0P6"}, {"DNJ","I00V"}, {"DNK","I0DL"}, {"DNL","I0DR"}, {"DNM","I0DR"}, {"DNN","I01H"},
{"DNO","I0A6"}, {"DNP","I0A6"}, {"DNQ","I0A6"}, {"DNb","I0CR"}, {"DNc","sbch"}, {"DNd","clsd"}, {"DNe","oslo"}, {"DNf","I0C6"},
{"DNg","azhr"}, {"DNh","I01S"}, {"DNi","rat9"}, {"DNj","rat9"}, {"DNk","rat9"}, {"DNl","rat9"}, {"DNm","I017"}, {"DNn","I017"},
{"DNo","I02J"}, {"DNp","I02J"}, {"DNq","I02J"}, {"DNr","I0NH"}, {"DNs","I0NH"}, {"DNt","I0NH"}, {"DNu","I0OD"}, {"DNv","I0P8"},
{"DNw","I0P8"}, {"DNx","I01Y"}, {"DNy","I01Y"}, {"DNz","I01P"}, {"DO6","I0EF"}, {"DO7","I0EF"}, {"DOA","I018"}, {"DOB","I0EY"},
{"DOC","I0EY"}, {"DOD","I0EY"}, {"DOE","I09F"}, {"DOF","I09F"}, {"DOG","I09F"}, {"DOH","I00Q"}, {"DOI","I00Q"}, {"DOJ","I01W"},
{"DOK","I01W"}, {"DOL","I02F"}, {"DOr","I03Y"}, {"DOv","I0RK"}, {"DPU","I0PA"}, {"DPe","rde2"}, {"DPf","I0AW"}, {"DPg","I0AW"},
{"DPh","I01L"}, {"DPi","I01L"}, {"DPj","I0JY"}, {"DPl","I0BF"}, {"DPn","I0PA"}, {"DPo","rwat"}, {"DPp","shea"}, {"DPq","I005"},
{"DPr","I005"}, {"DPs","I01I"}, {"DPt","I0LM"}, {"DQ6","I01J"}, {"DQJ","I01L"}, {"DQT","I018"}, {"DQU","I04H"}, {"DQV","I04H"},
{"DQW","I04H"}, {"DQX","I04H"}, {"DQi","I078"}, {"DQj","I078"}, {"DQv","I0KT"}, {"DQw","I0KT"}, {"DQx","I0KT"}, {"DQy","I0KT"},
{"DRa","I0JI"}, {"DRo","I0IW"}, {"DS9","I0GB"}, {"DSc","I0QI"}, {"DSd","I0QI"}, {"DSf","I0EG"}, {"DSg","I0EG"}, {"DTL","I005"},
{"DTQ","dsum"}, {"DTR","I00W"}, {"DTS","I00W"}, {"DTT","I00W"}, {"DTU","I0NP"}, {"DTV","I0NP"}, {"DTW","I0FQ"}, {"DTX","I0FQ"},
{"DTY","I01N"}, {"DTZ","I0OB"}, {"DTa","I0OB"}, {"DTb","I0OJ"}, {"DTc","I0OJ"}, {"DTd","I012"}, {"DTe","I0EJ"}, {"DTf","I0EI"},
{"DTg","I0EX"}, {"DTh","I0A2"}, {"DTi","I0A2"}, {"DTj","I076"}, {"DTk","I076"}, {"DTl","I0EV"}, {"DTm","I0EV"}, {"DTn","I010"},
{"DTo","I010"}, {"DTp","I02Z"}, {"DTq","I02Z"}, {"DTr","I00Z"}, {"DTs","I02H"}, {"DTt","I032"}, {"DTu","I032"}, {"DU5","I0FP"},
{"DU6","I0A5"}, {"DU8","I015"}, {"DU9","I015"}, {"DUR","I0K0"}, {"DUW","I0RT"}, {"DUX","I0RT"}, {"DV0","I02L"}, {"DV1","I030"},
{"DV2","I030"}, {"DV3","I030"}, {"DVB","I0LJ"}, {"DVC","I0LJ"}, {"DVD","I0LJ"}, {"DVE","I0LJ"}, {"DVF","engs"}, {"DVG","engs"},
{"DVH","I07F"}, {"DVJ","I01R"}, {"DVK","I01R"}, {"DVL","I020"}, {"DVM","I022"}, {"DVN","I022"}, {"DVO","I022"}, {"DVP","I022"},
{"DVR","I0CF"}, {"DVg","sor7"}, {"DVh","I0DY"}, {"DVi","I0B8"}, {"DVj","I0NB"}, {"DVk","I00H"}, {"DVl","I0AX"}, {"DVm","I01J"},
{"DVn","I095"}, {"DVo","I01Q"}, {"DVp","I01Q"}, {"DVq","I01Q"}, {"DVr","I07C"}, {"DVx","I0B8"}, {"DVy","I02L"}, {"DVz","I02L"},
{"DXQ","I0PA"}, {"DXR","I0PA"}, {"DXU","I005"}, {"DY1","I0QI"}, {"DY2","I0AL"}, {"DY3","I0AL"}, {"DY4","I0BD"}, {"DY5","I02R"},
{"DY6","I02R"}, {"DY8","sor5"}, {"DZj","I0QZ"}, {"Da2","I04X"}, {"Da3","I04X"}, {"DaQ","I04X"}, {"DaR","I04X"}, {"DaT","I0LG"},
{"DaU","ssan"}, {"DaV","I02I"}, {"DaW","I02I"}, {"DaX","I02I"}, {"DaY","rat3"}, {"DaZ","I0DX"}, {"Daa","I0E0"}, {"Db3","woms"},
{"DbD","I04V"}, {"DbE","I04V"}, {"DbF","I04V"}, {"DbG","I04V"}, {"Dbi","I04X"}, {"Dbj","I04X"}, {"Dc9","I04U"}, {"DcF","woms"},
{"DcG","I04U"}, {"DcH","I04U"}, {"DcJ","I04V"}, {"DcQ","I04X"}, {"Dch","I04U"}, {"DdA","I04U"}, {"Df8","I00L"}, {"Df9","kpin"},
{"Dg1","I0DN"}, {"Dg2","I0DN"}, {"Dg3","I0DN"}, {"Dg4","I0OH"}, {"Dg5","I0OF"}, {"Dg6","I0P8"}, {"Dg7","I00Q"}, {"Dg8","I0EY"},
{"Dg9","jdrn"}, {"DgA","rat3"}, {"DgB","I020"}, {"DgC","I020"}, {"DgD","I0A5"}, {"DgE","I0A5"}, {"DgF","I022"}, {"DgG","I022"},
{"DgH","I0OC"}, {"DgI","I0OC"}, {"DgJ","I0JB"}, {"DgK","I0N3"}, {"DgL","I0N3"}, {"DgM","tgxp"}, {"DgN","I0P4"}, {"DgO","I0P4"},
{"DgP","I015"}, {"DgQ","I015"}, {"DgR","I01L"}, {"DgS","I0N4"}, {"DgU","I0FH"}, {"DgV","I0FH"}, {"DgW","I0FH"}, {"DgX","I0N8"},
{"DgY","I09K"}, {"Dgb","kybl"}, {"Dgc","I0JY"}, {"Dgd","I0E3"}, {"Dge","I0N9"}, {"Dgf","I079"}, {"Dgg","I0P9"}, {"Dgh","I0P9"},
{"Dgi","shea"}, {"Dgj","shea"}, {"Dgk","I0LK"}, {"Dgl","I0LK"}, {"Dgm","I02R"}, {"Dgn","I02R"}, {"Dgo","I02R"}, {"Dgp","I02R"},
{"Dgq","I02R"}, {"Dgr","I00R"}, {"Dgs","I00R"}, {"Dgt","I01S"}, {"Dgu","I01S"}, {"Dgv","I01Z"}, {"Dgw","I00F"}, {"Dgx","dkfw"},
{"Dgy","dkfw"}, {"Dgz","sor8"}, {"DhA","I0ND"}, {"DhB","rump"}, {"DhC","rump"}, {"DhD","rump"}, {"DhE","I0IS"}, {"DhF","wtlg"},
{"DhG","I0NE"}, {"DhH","I0NE"}, {"DhI","I07C"}, {"DhJ","I07C"}, {"DhK","I0DA"}, {"DhL","I0DA"}, {"DhM","I0DA"}, {"DhN","I02K"},
{"DhO","I02K"}, {"DhP","I02K"}, {"DhQ","I01J"}, {"DhR","I01V"}, {"DhS","I0C2"}, {"DhT","I0C2"}, {"DhU","evtl"}, {"DhV","I0DR"},
{"DhW","I0DR"}, {"DhZ","I0E1"}, {"Dha","ocor"}, {"Dhb","ocor"}, {"Dhc","I03A"}, {"Dhd","I03A"}, {"Dhe","I0P6"}, {"Dhg","I0P5"},
{"Dhh","I014"}, {"Dhi","I014"}, {"Dhj","I0GR"}, {"Dhk","I01X"}, {"Dhl","I00Z"}, {"Dhm","I00Z"}, {"Dhn","I02H"}, {"Dho","I0NP"},
{"Dhp","I0NP"}, {"Dhq","oflg"}, {"Dhr","I0EX"}, {"Dhs","I0EE"}, {"Dht","I0EE"}, {"Dhy","fgfh"}, {"Dhz","fgfh"}, {"DiM","I0PT"},
{"DiN","I0QC"}, {"DiO","I0MU"}, {"DiP","I0L3"}, {"DiQ","I03Q"}, {"DiR","I0LB"}, {"DiS","I0QK"}, {"DiT","I000"}, {"DiU","I000"},
{"DiV","I000"}, {"DiW","I0PI"}, {"DiX","I0JN"}, {"DiY","I0RI"}, {"DiZ","I03G"}, {"Dik","I0EO"}, {"Dil","I0H8"}, {"Dim","I0FC"},
{"Din","I0HJ"}, {"Dio","I0PU"}, {"Dip","I0PU"}, {"Diq","I001"}, {"Dit","I0QL"}, {"DjY","I0LG"}, {"Dja","I0N8"},
{"Djb","I0N8"}, {"Djw","I01L"}, {"Dk5","I0GB"}, {"Dk6","I0GB"}, {"DlK","I04V"}, {"DlL","I04V"}, {"DlM","I04U"}, {"DlN","I04U"},
{"DlO","I04U"}, {"DlP","I04U"}, {"DlU","I04X"}, {"DlV","I04X"}, {"DlY","I04X"}, {"DlZ","I04X"}, {"Dlh","I04V"}, {"Dlk","I04X"},
{"Dmj","I0SA"}, {"Dmw","I008"}, {"E0A","I0BF"}, {"E0B","I0PA"}, {"E0C","I0PA"}, {"E0E","I0PA"}, {"E0F","I0PA"}, {"E0G","I0P9"},
{"E0H","I0PA"}, {"E0I","rwat"}, {"E0K","rwat"}, {"E0L","rwat"}, {"E0M","rwat"}, {"E0N","shea"}, {"E0O","shea"}, {"E0P","shea"},
{"E0Q","shea"}, {"E0R","I005"}, {"E0S","I005"}, {"E0T","I005"}, {"E0U","I005"}, {"E0V","I005"}, {"E0W","I005"}, {"E0X","I005"},
{"E0Y","I01I"}, {"E0Z","I01I"}, {"E0a","I01I"}, {"E0b","I01I"}, {"E0c","I01I"}, {"E0d","I01I"}, {"E0e","I01I"}, {"E0f","I01I"},
{"E0g","I01I"}, {"E0h","I01I"}, {"E0i","I0LM"}, {"E0j","I0LM"}, {"E0k","I0LM"}, {"E0l","I0LM"}, {"E0m","I0LM"}, {"E0n","I0LM"},
{"E0o","I0LM"}, {"E0p","I0LK"}, {"E0q","I0LK"}, {"E0r","I0LK"}, {"E0u","I0FD"}, {"E1b","brac"}, {"E1l","I0OG"}, {"E2M","I01L"},
{"E2N","I01L"}, {"E2O","I01L"}, {"E2P","I01L"}, {"E2Q","I01L"}, {"E2R","I01L"}, {"E2S","I01L"}, {"E32","sor5"}, {"E33","sor5"},
{"E34","sor5"}, {"E35","sor5"}, {"E36","sor5"}, {"E3W","I018"}, {"E3Y","I018"}, {"E3Z","I018"}, {"E3a","I018"}, {"E3b","I018"},
{"E3c","I018"}, {"E3d","I018"}, {"E3e","I018"}, {"E3f","I018"}, {"E3g","I018"}, {"E3h","I04H"}, {"E3i","I04H"}, {"E3j","I04H"},
{"E3k","I04H"}, {"E3l","I04H"}, {"E3m","I04H"}, {"E3n","I04H"}, {"E3o","I04H"}, {"E3p","I04H"}, {"E3q","I04H"}, {"E3r","I04H"},
{"E3t","I04H"}, {"E3u","I04H"}, {"E40","I0PA"}, {"E41","I0PA"}, {"E42","I0PA"}, {"E43","I0PA"}, {"E44","I0PA"}, {"E45","I0PA"},
{"E46","I0PA"}, {"E47","I0PA"}, {"E4Z","shwd"}, {"E4a","shwd"}, {"E4w","sor4"}, {"E4x","sor4"}, {"E4y","sor4"}, {"E4z","I0PA"},
{"E50","I026"}, {"E5U","I078"}, {"E5V","I078"}, {"E5W","I078"}, {"E5X","I078"}, {"E5Y","I078"}, {"E5Z","I078"}, {"E5a","I078"},
{"E5b","I078"}, {"E60","I0KT"}, {"E6l","I02T"}, {"E6m","I02T"}, {"E6n","I02T"}, {"E6q","I0KT"}, {"E6r","I0KT"}, {"E6s","I0KT"},
{"E6t","I0KT"}, {"E6u","I0KT"}, {"E6v","I0KT"}, {"E6w","I0KT"}, {"E6x","I0KT"}, {"E6y","I0KT"}, {"E6z","I0KT"}, {"E72","I0RS"},
{"E7K","I0E2"}, {"E7w","I0RS"}, {"E8A","I01J"}, {"E8B","I01J"}, {"E8C","I01J"}, {"E8D","I01J"}, {"E8E","I01J"}, {"E9A","pmna"},
{"E9B","I0DS"}, {"E9C","I0DU"}, {"E9D","prvt"}, {"E9F","I07B"}, {"E9L","I0BR"}, {"E9O","I0C1"}, {"EQo","I01W"}, {"ER1","I0JI"},
{"ER4","I0JI"}, {"ER5","I0JI"}, {"ER6","I0JI"}, {"ER7","I0JI"}, {"ERC","brac"}, {"ESG","I0SA"}, {"ESM","I0H6"}, {"ESN","I0H6"},
{"ESO","I0H6"}, {"ESm","I0RU"}, {"ET0","I0H6"}, {"ETy","I0H6"}, {"ETz","I0H6"}, {"EUi","I00H"}, {"EV3","I04U"}, {"EV4","I04U"},
{"EV5","I04U"}, {"EV7","I04U"}, {"EVk","I0RU"}, {"EVu","I0RU"}, {"EVv","I0RU"}, {"EVw","I0RU"}, {"EVx","I0RU"}, {"EWM","I0RU"},
{"EWN","I0RU"}, {"EWy","gobm"}, {"EXM","I07F"}, {"EXb","I095"}, {"EXc","I02H"}, {"EXs","I01Y"}, {"EYH","I0AX"}, {"EYR","I04V"},
{"EYS","I04V"}, {"EYx","I0PX"}, {"EYy","I0PX"}, {"E_H","I0NG"}, {"E_I","I0NG"}, {"E_J","I0NG"}, {"E_b","I0JI"}, {"E_c","I0JI"},
{"E_d","I0JI"}, {"E_e","I0JI"}, {"E_l","I0JI"}, {"E_m","I0JI"}, {"E_n","I0JI"}, {"E_o","I0JI"}, {"E_p","I0JI"}, {"E_q","I0JI"},
{"E_r","I0JI"}, {"E_s","I0JI"}, {"EaD","I0GB"}, {"EaH","I0GB"}, {"EaM","I0GB"}, {"Ead","I0GB"}, {"EbN","I0BR"}, {"EbP","pinv"},
{"EbW","I008"}, {"EcY","tkno"}, {"Ed0","I01A"}, {"Ed1","I024"}, {"Ed2","I024"}, {"Ed3","I024"}, {"Ed4","I024"}, {"Ed5","I024"},
{"Ed6","I024"}, {"Ed7","I024"}, {"Ed8","I024"}, {"Ed9","I02C"}, {"Edb","I03S"}, {"Edd","I03S"}, {"Ede","I03S"}, {"Edf","I03S"},
{"Edh","I01M"}, {"Edi","I01M"}, {"Edj","I01X"}, {"Edk","I01X"}, {"Edl","I01X"}, {"Edm","I01X"}, {"Edn","I05G"}, {"Edo","I05G"},
{"Edp","I023"}, {"Edq","I023"}, {"Edr","I023"}, {"Eds","I01A"}, {"Edt","I01A"}, {"Edu","I01A"}, {"Edv","I01A"}, {"Edw","I01A"},
{"Edx","I01A"}, {"Edy","I01A"}, {"Edz","I01A"}, {"EeA","I02C"}, {"EeB","I02C"}, {"EeC","I02C"}, {"EeD","I02C"}, {"EeE","I037"},
{"EeF","I037"}, {"EeG","I037"}, {"EeH","I037"}, {"EeP","rin1"}, {"EfA","I0OI"}, {"Ehx","I0KV"}, {"Ei8","I02R"}, {"Ei9","I02R"},
{"EjA","I02R"}, {"Ek0","I0PP"}, {"Ek1","I0PP"}, {"Ek2","k3m2"}, {"Ek3","I0NM"}, {"Ek4","I0JZ"}, {"Ek5","I0JZ"}, {"Ek6","I0JZ"},
{"Ek7","I0EF"}, {"Ek8","I0EF"}, {"Ek9","I0EF"}, {"EkS","I0CQ"}, {"EkT","I097"}, {"EkU","I097"}, {"EkV","stwa"}, {"EkW","blba"},
{"EkX","I0C8"}, {"EkY","I092"}, {"EkZ","I092"}, {"Eka","I092"}, {"Ekg","I0PP"}, {"Ekh","I0PP"}, {"Eki","I099"}, {"Ekj","I0D5"},
{"Ekk","I0GP"}, {"Ekl","I0GP"}, {"Ekm","I0GP"}, {"Ekn","I0BT"}, {"Eko","I0BT"}, {"Ekp","I06E"}, {"Ekq","I06E"}, {"Ekr","mcou"},
{"Eks","mcou"}, {"Ekt","crdt"}, {"Eku","crdt"}, {"Ekv","rots"}, {"Ekw","rots"}, {"Ekx","srtl"}, {"Eky","srtl"}, {"Ekz","I0IB"},
{"El0","I0JS"}, {"El1","I0JS"}, {"El2","I0JS"}, {"El3","I0JS"}, {"El4","I0JX"}, {"El5","I0LX"}, {"El6","I0LX"}, {"El7","I0LX"},
{"El8","I0LX"}, {"El9","I0OE"}, {"ElA","I0EF"}, {"ElB","I0EF"}, {"ElC","I0EF"}, {"ElD","I03A"}, {"ElE","I03A"}, {"ElF","I03A"},
{"ElG","I03A"}, {"ElH","I03A"}, {"ElK","I03A"}, {"ElM","I03A"}, {"ElN","dust"}, {"ElO","dust"}, {"ElP","dust"}, {"ElQ","dust"},
{"ElR","dust"}, {"ElS","dust"}, {"ElT","pinv"}, {"ElU","pinv"}, {"ElV","pinv"}, {"ElW","pinv"}, {"ElX","pinv"}, {"ElY","pinv"},
{"ElZ","pinv"}, {"Ela","ledg"}, {"Elb","anfg"}, {"Elc","anfg"}, {"Eld","anfg"}, {"Ele","I0LW"}, {"Elf","I0LW"}, {"Elg","I0LW"},
{"Elh","I0P6"}, {"Eli","I0P6"}, {"Elm","I0JA"}, {"Eln","I0NL"}, {"Elo","I0J9"}, {"Elp","I0J9"}, {"Elq","I0NK"}, {"Elr","I0NK"},
{"Els","tstr"}, {"Elt","tstr"}, {"Elv","I031"}, {"Elw","I031"}, {"Ely","I031"}, {"Elz","I031"}, {"Em0","I0A6"}, {"Em1","I0A6"},
{"Em2","I0A6"}, {"Em3","I0A6"}, {"Em4","I0A6"}, {"Em5","I0A6"}, {"Em6","I0A6"}, {"Em7","I0A6"}, {"EmA","I0OE"}, {"EmB","I0CH"},
{"EmC","I0CH"}, {"EmD","I0CH"}, {"EmE","I09C"}, {"EmF","I09C"}, {"EmG","I09C"}, {"EmH","I09C"}, {"EmI","I09C"}, {"EmJ","I09C"},
{"EmK","I09C"}, {"EmL","I0P6"}, {"EmM","I0P6"}, {"EmN","I0P6"}, {"EmO","I0P6"}, {"EmP","I0P6"}, {"EmQ","I0P6"}, {"EmR","I0P6"},
{"EmS","I0P6"}, {"EmT","I0P6"}, {"EmU","I0P6"}, {"EmV","I0P6"}, {"EmW","I0P6"}, {"EmX","I0P6"}, {"EmY","I0P6"}, {"EmZ","I0P6"},
{"Ema","I0P6"}, {"Emb","mlst"}, {"Emc","mlst"}, {"Emd","mlst"}, {"Eme","mlst"}, {"Emf","mlst"}, {"Emg","mlst"}, {"Emh","mlst"},
{"Emi","I00V"}, {"Emj","I00V"}, {"Emk","I00V"}, {"Eml","I00V"}, {"Emm","I00V"}, {"Emn","I0DL"}, {"Emo","I0DL"}, {"Emp","I0DL"},
{"Emq","I0DR"}, {"Emr","I0DR"}, {"Ems","I0DR"}, {"Emt","I0DR"}, {"Emu","I0DR"}, {"Emv","I0DR"}, {"Emw","I0DR"}, {"Emx","I01H"},
{"Emy","I01H"}, {"Emz","I01H"}, {"En0","I0NI"}, {"En1","I0CO"}, {"En2","I0CO"}, {"En3","I0CO"}, {"En4","I0CO"}, {"En5","I0CO"},
{"En6","bzbf"}, {"En7","bzbf"}, {"En8","jpnt"}, {"En9","oslo"}, {"EnH","I0C9"}, {"EnI","I0C9"}, {"EnK","I0C9"}, {"EnL","I0C9"},
{"EnM","I0C9"}, {"EnN","I0C9"}, {"EnZ","spsh"}, {"Ena","I0C0"}, {"Enb","hval"}, {"Enc","will"}, {"Enf","I0GN"}, {"Eng","I0GN"},
{"Enh","I0GN"}, {"Eni","I088"}, {"Enj","I0CR"}, {"Enk","I0CR"}, {"Enl","I0CR"}, {"Enm","sbch"}, {"Enn","sbch"}, {"Eno","sbch"},
{"Enp","sbch"}, {"Enq","sbch"}, {"Enr","sbch"}, {"Ens","sbch"}, {"Ent","clsd"}, {"Enu","clsd"}, {"Env","I0NI"}, {"Enw","I0NI"},
{"Enx","I0NI"}, {"Eny","I0NI"}, {"Enz","I0NI"}, {"Eo0","I017"}, {"Eo2","I017"}, {"Eo3","I017"}, {"Eo4","I017"}, {"Eo5","I017"},
{"Eo6","I017"}, {"Eo7","I02J"}, {"Eo8","I02J"}, {"Eo9","I02J"}, {"EoA","oslo"}, {"EoB","oslo"}, {"EoC","oslo"}, {"EoD","oslo"},
{"EoE","I0C6"}, {"EoF","I0C6"}, {"EoG","I0C6"}, {"EoH","I0C6"}, {"EoI","I0C6"}, {"EoJ","I0C6"}, {"EoK","I0C6"}, {"EoL","azhr"},
{"EoM","azhr"}, {"EoN","azhr"}, {"EoO","azhr"}, {"EoP","azhr"}, {"EoQ","azhr"}, {"EoR","azhr"}, {"EoS","I01S"}, {"EoT","I01S"},
{"EoU","I01S"}, {"EoV","I01S"}, {"EoW","I01S"}, {"EoX","I0DO"}, {"EoY","I0DO"}, {"EoZ","I0DO"}, {"Eoa","I0DO"}, {"Eob","I0DO"},
{"Eoc","I0DO"}, {"Eod","I0DO"}, {"Eoe","I0DO"}, {"Eof","I0DO"}, {"Eog","I0EH"}, {"Eoh","I0EH"}, {"Eoi","I0B3"}, {"Eoj","I0B3"},
{"Eok","I0B3"}, {"Eol","I0B3"}, {"Eom","I0D9"}, {"Eon","I0D9"}, {"Eoo","I0D9"}, {"Eop","I0D9"}, {"Eoq","I0D9"}, {"Eor","scul"},
{"Eos","scul"}, {"Eot","scul"}, {"Eou","scul"}, {"Eow","I0J6"}, {"Eox","I0J6"}, {"Eoy","I0J6"}, {"Eoz","I0J6"}, {"Ep0","I01P"},
{"Ep1","I027"}, {"Ep2","I027"}, {"Ep3","I027"}, {"Ep4","I02X"}, {"Ep5","I02X"}, {"Ep6","I02X"}, {"Ep7","I02X"}, {"Ep8","I02X"},
{"Ep9","I02X"}, {"EpA","I02J"}, {"EpB","I02J"}, {"EpC","I02J"}, {"EpD","I0IL"}, {"EpE","I0IL"}, {"EpF","I0IL"}, {"EpG","I02J"},
{"EpH","I02J"}, {"EpI","I02J"}, {"EpJ","I02J"}, {"EpK","I02J"}, {"EpL","I02J"}, {"EpM","I0NH"}, {"EpN","I0NH"}, {"EpO","I0NH"},
{"EpP","I0NH"}, {"EpQ","I0NH"}, {"EpR","I0NH"}, {"EpS","I0NH"}, {"EpT","I0NH"}, {"EpU","I0NH"}, {"EpV","I0OD"}, {"EpW","I0OD"},
{"EpX","I0OH"}, {"EpY","I0OH"}, {"EpZ","I0OH"}, {"Epa","I0OH"}, {"Epb","I0OT"}, {"Epc","I0OT"}, {"Epd","I0P8"}, {"Epe","I0P8"},
{"Epf","I0P8"}, {"Epg","I0P8"}, {"Eph","I0P8"}, {"Epi","I01Y"}, {"Epj","I01Y"}, {"Epk","I01Y"}, {"Epl","I01Y"}, {"Epm","I01Y"},
{"Epn","I01Y"}, {"Epo","I01Y"}, {"Epp","I01Y"}, {"Epq","I01Y"}, {"Epr","I01Y"}, {"Eps","I01Y"}, {"Ept","I01Y"}, {"Epu","I01P"},
{"Epv","I01P"}, {"Epw","I01P"}, {"Epx","I01P"}, {"Epy","I01P"}, {"Epz","I01P"}, {"Eq0","I02Y"}, {"Eq1","I02Y"}, {"Eq2","I02Y"},
{"Eq3","I02Y"}, {"Eq4","I02Y"}, {"Eq5","I01W"}, {"Eq6","I01W"}, {"Eq7","I01W"}, {"Eq8","I01W"}, {"Eq9","I01W"}, {"EqA","I02X"},
{"EqB","I0CT"}, {"EqC","I0CT"}, {"EqD","I0CT"}, {"EqE","I0CT"}, {"EqF","I0CT"}, {"EqG","I0CT"}, {"EqH","I0CT"}, {"EqI","I018"},
{"EqJ","I018"}, {"EqK","I0EY"}, {"EqL","I0EY"}, {"EqM","I0EY"}, {"EqN","I0EY"}, {"EqO","I0EY"}, {"EqP","I0EY"}, {"EqQ","I0EY"},
{"EqR","I0EY"}, {"EqS","I0EY"}, {"EqT","I0EY"}, {"EqU","I0EY"}, {"EqV","I0EY"}, {"EqW","I0EY"}, {"EqX","I09F"}, {"EqY","I09F"},
{"EqZ","I09F"}, {"Eqa","I09F"}, {"Eqb","I09F"}, {"Eqc","I09F"}, {"Eqd","I09F"}, {"Eqe","I09F"}, {"Eqf","I09F"}, {"Eqg","I09F"},
{"Eqh","I09F"}, {"Eqi","I09F"}, {"Eqj","I09F"}, {"Eqk","I09F"}, {"Eql","I09F"}, {"Eqm","I09F"}, {"Eqn","I09F"}, {"Eqo","I09F"},
{"Eqp","I09F"}, {"Eqq","I09F"}, {"Eqr","I00Q"}, {"Eqs","I00Q"}, {"Eqt","I00Q"}, {"Equ","I00Q"}, {"Eqv","I00Q"}, {"Eqw","I00Q"},
{"Eqx","I00Q"}, {"Eqy","I00Q"}, {"Eqz","I02Y"}, {"ErA","I01W"}, {"ErB","I01W"}, {"ErC","I01W"}, {"ErD","I01W"}, {"ErE","I01W"},
{"ErF","I01W"}, {"ErG","I02F"}, {"ErH","I02F"}, {"ErI","I02F"}, {"ErJ","I02F"}, {"EtP","I0FL"}, {"EuH","I03Y"}, {"EuI","I03Y"},
{"EuJ","I03Y"}, {"EuK","I03Y"}, {"EuL","I03Y"}, {"EuN","engs"}, {"EuO","engs"}, {"EuQ","engs"}, {"EuR","engs"}, {"EuS","engs"},
{"EuT","engs"}, {"Eua","I0RK"}, {"Eub","I0RK"}, {"Euc","I0RK"}, {"Eud","I0RK"}, {"Eue","I0RK"}, {"Euf","I0RK"}, {"Eug","iwbr"},
{"Euh","iwbr"}, {"Eui","iwbr"}, {"Euj","iwbr"}, {"EvS","rat6"}, {"EvT","I0EF"}, {"EvU","I0EF"}, {"EvV","I0EF"}, {"EvW","I0EF"},
{"EvX","I0EF"}, {"EwV","hbth"}, {"EwW","hbth"}, {"EwY","hbth"}, {"EwZ","hbth"}, {"Ewa","hbth"}, {"Ewb","hbth"}, {"ExG","sreg"},
{"ExH","sreg"}, {"ExI","sreg"}, {"ExJ","sreg"}, {"ExK","sreg"}, {"Exl","I0PA"}, {"Exm","I0PA"}, {"Exn","I0PA"}, {"Exo","I0PA"},
{"Exp","I0PA"}, {"Exq","I0PA"}, {"Exr","I0PA"}, {"Ey0","rde2"}, {"Ey1","rde2"}, {"Ey2","rde2"}, {"Ey3","rde2"}, {"Ey4","rde2"},
{"Ey5","I0N4"}, {"Ey6","I0N4"}, {"Ey7","tkno"}, {"Ey8","tkno"}, {"Ey9","tkno"}, {"EyW","skrt"}, {"EyX","skrt"}, {"EyY","skrt"},
{"EyZ","skrt"}, {"Eya","skrt"}, {"Eyb","skrt"}, {"Eyc","bspd"}, {"Eyd","rin1"}, {"Eyf","I0CU"}, {"Eyo","sbok"}, {"Eyp","I0IQ"},
{"Eyq","fgrd"}, {"Eyr","I05E"}, {"Eys","I05E"}, {"Eyt","I05E"}, {"Eyu","I05E"}, {"Eyv","rde2"}, {"Eyw","rde2"}, {"Eyx","rde2"},
{"Eyy","rde2"}, {"Eyz","rde2"}, {"Ez2","I079"}, {"Ez3","I079"}, {"Ez4","I079"}, {"Ez5","I0BF"}, {"Ez6","I0BF"}, {"Ez7","I0BF"},
{"Ez8","I0BF"}, {"Ez9","I0BF"}, {"EzA","tkno"}, {"EzB","tkno"}, {"EzC","tkno"}, {"EzD","tkno"}, {"EzE","tkno"}, {"EzF","kgal"},
{"EzG","kgal"}, {"EzH","I0AW"}, {"EzI","I0AW"}, {"EzJ","I0AW"}, {"EzK","I0AW"}, {"EzL","I0AW"}, {"EzM","I0AW"}, {"EzN","I0AW"},
{"EzO","I0AW"}, {"EzP","I0AW"}, {"EzQ","I0AW"}, {"EzR","I0AW"}, {"EzS","I0AW"}, {"EzT","I05E"}, {"EzU","I05E"}, {"EzV","I01L"},
{"EzW","I01L"}, {"EzX","I01L"}, {"EzY","I01L"}, {"EzZ","I01L"}, {"Eza","I01L"}, {"Ezb","I01L"}, {"Ezc","I01L"}, {"Ezd","I01L"},
{"Eze","I01L"}, {"Ezf","I0JY"}, {"Ezg","I0JY"}, {"Ezh","I0JY"}, {"Ezi","I0JY"}, {"Ezj","I0JY"}, {"Ezk","I0JY"}, {"Ezl","I0JY"},
{"Ezm","flag"}, {"Ezn","flag"}, {"Ezo","flag"}, {"Ezp","I0CA"}, {"Ezq","I0CA"}, {"Ezr","I0CA"}, {"Ezs","I0CA"}, {"Ezt","I0CA"},
{"Ezu","I0CA"}, {"Ezv","rej4"}, {"Ezw","rej4"}, {"Ezx","rej4"}, {"Ezy","rej4"}, {"Ezz","rej4"}, {"F0D","I04V"}, {"F0E","I04V"},
{"F0F","I04V"}, {"F0L","I04X"}, {"F0M","I04X"}, {"F0N","I04X"}, {"F0R","ofro"}, {"F0S","ofro"}, {"F0T","ofro"}, {"F0g","I0NN"},
{"F0h","I0NN"}, {"F1G","I0JI"}, {"F1H","I0JI"}, {"F1N","I04U"}, {"F1Z","I0EH"}, {"F1d","I0EH"}, {"F1e","I0EH"}, {"F20","I04U"},
{"F22","I04U"}, {"F23","I04U"}, {"F24","I04U"}, {"F2u","I04U"}, {"F2v","I04U"}, {"F7e","I02R"}, {"FA7","belv"}, {"FAg","I0LT"},
{"FAh","I0LT"}, {"FAj","I0LT"}, {"FAk","I0LT"}, {"FAl","I0LT"}, {"FAm","I0LT"}, {"FBD","I0IW"}, {"FBE","I0IW"}, {"FBF","I0IW"},
{"FBG","I0IW"}, {"FBH","I0IW"}, {"FBI","I0IT"}, {"FBJ","I0IT"}, {"FBK","I0IT"}, {"FBL","I0IT"}, {"FBR","I0IT"}, {"FBS","I0IW"},
{"FBT","I0IV"}, {"FBU","I0IV"}, {"FBc","I0PI"}, {"FBd","I0PI"}, {"FCe","I0B2"}, {"FCg","I0B2"}, {"FF0","I0QI"}, {"FF1","I0QI"},
{"FF2","I0QI"}, {"FF3","I0QI"}, {"FF4","I0QI"}, {"FF6","rwiz"}, {"FFr","I0QI"}, {"FFs","I0QI"}, {"FFt","I0QI"}, {"FFu","I0QI"},
{"FFv","I0QI"}, {"FFw","I0QI"}, {"FFx","I0QI"}, {"FFy","I0QI"}, {"FFz","I0QI"}, {"FGC","I0EG"}, {"FGD","I0EG"}, {"FGE","I0EG"},
{"FJQ","I005"}, {"FJR","I005"}, {"FJS","I005"}, {"FJT","I005"}, {"FJU","I005"}, {"FJV","I005"}, {"FJW","I005"}, {"FJX","I005"},
{"FJY","I005"}, {"FJZ","I005"}, {"FJa","I005"}, {"FJb","I005"}, {"FK0","I0AU"}, {"FK1","I00W"}, {"FK2","I00W"}, {"FK3","I00W"},
{"FK4","I00W"}, {"FK5","I00W"}, {"FK6","I00W"}, {"FK7","I00W"}, {"FK8","I00W"}, {"FK9","I00W"}, {"FKU","gfor"}, {"FKV","dsum"},
{"FKW","dsum"}, {"FKX","I0CE"}, {"FKY","I0CE"}, {"FKZ","I0CE"}, {"FKa","I0CE"}, {"FKb","I0CE"}, {"FKc","gcel"}, {"FKd","gcel"},
{"FKe","gcel"}, {"FKf","I07D"}, {"FKg","I07D"}, {"FKh","I07D"}, {"FKi","I07D"}, {"FKj","I07D"}, {"FKk","I07D"}, {"FKl","I07D"},
{"FKm","I07D"}, {"FKn","I07D"}, {"FKo","I07D"}, {"FKp","I07D"}, {"FKq","I0OV"}, {"FKr","I0OV"}, {"FKs","I0OV"}, {"FKt","I0O3"},
{"FKu","I0O3"}, {"FKv","I0O3"}, {"FKw","I0O3"}, {"FKx","k3m3"}, {"FKy","k3m3"}, {"FKz","I0AU"}, {"FL0","I0OI"}, {"FL1","I0OI"},
{"FL2","I0OI"}, {"FL3","I0OI"}, {"FL4","I0OI"}, {"FL5","I0OJ"}, {"FL6","I0OJ"}, {"FL7","I0OJ"}, {"FL8","I012"}, {"FL9","I012"},
{"FLA","I00W"}, {"FLB","I00W"}, {"FLC","I00W"}, {"FLD","I00W"}, {"FLE","I00W"}, {"FLF","I00W"}, {"FLG","I00W"}, {"FLH","I00W"},
{"FLI","I00W"}, {"FLJ","I0EE"}, {"FLK","I0EE"}, {"FLL","I0EE"}, {"FLM","stel"}, {"FLN","stel"}, {"FLO","stel"}, {"FLP","bzbe"},
{"FLQ","bzbe"}, {"FLR","bzbe"}, {"FLS","bzbe"}, {"FLT","bzbe"}, {"FLU","bzbe"}, {"FLV","bzbe"}, {"FLW","I0NP"}, {"FLX","I0NP"},
{"FLY","I0NP"}, {"FLZ","I0NP"}, {"FLa","I0NP"}, {"FLb","I0NP"}, {"FLc","I0NP"}, {"FLd","I0NP"}, {"FLe","I0FQ"}, {"FLf","I0FQ"},
{"FLg","I0FQ"}, {"FLh","I0FQ"}, {"FLi","I0FQ"}, {"FLj","I0FQ"}, {"FLk","I01N"}, {"FLl","I01N"}, {"FLm","I01N"}, {"FLn","I01N"},
{"FLo","I01N"}, {"FLp","I01N"}, {"FLq","I01N"}, {"FLr","I01N"}, {"FLs","I01N"}, {"FLt","I0OB"}, {"FLu","I0OB"}, {"FLv","I0OB"},
{"FLw","I0OB"}, {"FLx","I0OB"}, {"FLy","I0OI"}, {"FLz","I0OI"}, {"FM0","I032"}, {"FM1","I032"}, {"FM2","I032"}, {"FMA","I0EJ"},
{"FMB","I0EJ"}, {"FMC","I0EJ"}, {"FMD","I0EJ"}, {"FME","I0EJ"}, {"FMF","I0EI"}, {"FMG","I0EI"}, {"FMH","I0EI"}, {"FMI","I0EI"},
{"FMJ","I0EI"}, {"FMK","I0EI"}, {"FML","I0EI"}, {"FMM","I0EI"}, {"FMN","I0EI"}, {"FMO","I0EX"}, {"FMP","I0A2"}, {"FMQ","I0A2"},
{"FMR","I0A2"}, {"FMS","I0A2"}, {"FMT","I0A2"}, {"FMU","I076"}, {"FMV","I076"}, {"FMW","I076"}, {"FMX","I0EV"}, {"FMY","I0EV"},
{"FMZ","I0EV"}, {"FMa","I0EV"}, {"FMb","I0EV"}, {"FMc","I010"}, {"FMd","I010"}, {"FMe","I010"}, {"FMf","I010"}, {"FMg","I010"},
{"FMh","I010"}, {"FMi","I02Z"}, {"FMj","I02Z"}, {"FMk","I02Z"}, {"FMl","I02Z"}, {"FMm","I02Z"}, {"FMn","I00Z"}, {"FMo","I00Z"},
{"FMp","I00Z"}, {"FMq","I02H"}, {"FMr","I02H"}, {"FMs","I02H"}, {"FMt","I02H"}, {"FMu","I02H"}, {"FMv","I02H"}, {"FMw","I032"},
{"FMx","I032"}, {"FMy","I032"}, {"FMz","I032"}, {"FPM","I0K0"}, {"FPN","I0K0"}, {"FPP","I0K0"}, {"FPQ","I0K0"}, {"FPS","I0K0"},
{"FPU","I02T"}, {"FPV","I02T"}, {"FPp","I0RT"}, {"FPq","I0RT"}, {"FPs","I0RS"}, {"FPu","I0RT"}, {"FRu","I0LG"}, {"FRv","I0LG"},
{"FRw","I0LG"}, {"FRx","I0LG"}, {"FRy","I0LG"}, {"FRz","I0LG"}, {"FS1","I0LJ"}, {"FS2","I0LJ"}, {"FS3","I0LJ"}, {"FS4","I0LJ"},
{"FS6","I0LJ"}, {"FS7","I0LJ"}, {"FS8","I0LJ"}, {"FS9","I0LJ"}, {"FSQ","ratc"}, {"FSR","cnhn"}, {"FSS","cnhn"}, {"FST","cnhn"},
{"FSU","I0FP"}, {"FSV","I0FP"}, {"FSW","I0FP"}, {"FSX","I0FP"}, {"FSY","I0FP"}, {"FSZ","I0FP"}, {"FSa","I0A5"}, {"FSf","I0A5"},
{"FSg","I0A5"}, {"FSh","I0A5"}, {"FSi","I015"}, {"FSj","I015"}, {"FSk","I015"}, {"FSl","I015"}, {"FSm","I015"}, {"FSn","I015"},
{"FSo","I015"}, {"FSp","I015"}, {"FSq","I0MZ"}, {"FSr","I0MZ"}, {"FSs","I0MZ"}, {"FSt","I0OS"}, {"FSu","I0OS"}, {"FSv","I0OS"},
{"FSw","I0P4"}, {"FSx","I0P4"}, {"FSy","I0P4"}, {"FSz","I0LJ"}, {"FT0","I022"}, {"FT1","I022"}, {"FT2","I022"}, {"FT3","I022"},
{"FT4","I022"}, {"FT5","I022"}, {"FT6","I022"}, {"FT7","I022"}, {"FT8","I022"}, {"FT9","I022"}, {"FTA","I0LJ"}, {"FTB","I0LJ"},
{"FTC","I0GS"}, {"FTD","I0GS"}, {"FTE","I0GS"}, {"FTF","I0GS"}, {"FTG","I01K"}, {"FTH","I0N3"}, {"FTI","I0N3"}, {"FTJ","engs"},
{"FTL","engs"}, {"FTN","engs"}, {"FTQ","engs"}, {"FTR","engs"}, {"FTS","engs"}, {"FTT","engs"}, {"FTU","I07F"}, {"FTV","I07F"},
{"FTW","I07F"}, {"FTX","I07F"}, {"FTY","I07F"}, {"FTZ","I07F"}, {"FTa","I07F"}, {"FTb","I07F"}, {"FTc","I07F"}, {"FTd","I07F"},
{"FTe","I07F"}, {"FTf","I01R"}, {"FTg","I01R"}, {"FTh","I01R"}, {"FTi","I01R"}, {"FTj","I02A"}, {"FTk","I02A"}, {"FTl","I02A"},
{"FTm","I02A"}, {"FTn","I02A"}, {"FTo","I02A"}, {"FTp","I020"}, {"FTq","I020"}, {"FTr","I020"}, {"FTs","I020"}, {"FTt","I020"},
{"FTu","I020"}, {"FTv","I01O"}, {"FTw","I01O"}, {"FTx","I01O"}, {"FTy","I01O"}, {"FTz","I022"}, {"FUA","I022"}, {"FUU","I0CF"},
{"FUV","I0CF"}, {"FV0","I02G"}, {"FV1","esaz"}, {"FV2","rde3"}, {"FV3","rde3"}, {"FV5","I0DY"}, {"FV6","I01V"}, {"FV7","I01V"},
{"FV8","I01V"}, {"FVC","I0FD"}, {"FVI","I0FD"}, {"FVd","pnvu"}, {"FVe","pnvu"}, {"FVf","pnvu"}, {"FVh","lgdh"}, {"FVi","I0GO"},
{"FVj","I0GO"}, {"FVk","I0GO"}, {"FVl","I0CP"}, {"FVm","I0C7"}, {"FVn","I0C7"}, {"FVo","I0C7"}, {"FVp","sor7"}, {"FVq","sor7"},
{"FVr","sor7"}, {"FVs","sor7"}, {"FVt","rag1"}, {"FVw","mgtk"}, {"FVx","I028"}, {"FVy","I028"}, {"FVz","I02G"}, {"FW5","I01T"},
{"FW6","I01T"}, {"FW7","I01T"}, {"FW8","I01T"}, {"FW9","I01T"}, {"FWA","I01V"}, {"FWB","I01V"}, {"FWC","I01V"}, {"FWD","I01V"},
{"FWE","I0B8"}, {"FWF","I0B8"}, {"FWG","I0B8"}, {"FWH","I0NC"}, {"FWI","I0NB"}, {"FWJ","I0NB"}, {"FWK","I0OM"}, {"FWL","I00H"},
{"FWM","I00H"}, {"FWN","I00H"}, {"FWO","I00H"}, {"FWP","I00H"}, {"FWQ","I00H"}, {"FWR","I00H"}, {"FWS","I00H"}, {"FWT","I00H"},
{"FWU","I00H"}, {"FWV","I0AX"}, {"FWW","I0AX"}, {"FWX","I0AX"}, {"FWY","I0AX"}, {"FWZ","I0AX"}, {"FWa","I0AX"}, {"FWb","I0AX"},
{"FWc","I01J"}, {"FWd","I01J"}, {"FWe","I095"}, {"FWf","I095"}, {"FWg","I095"}, {"FWh","I095"}, {"FWi","I01U"}, {"FWj","I01U"},
{"FWk","I01U"}, {"FWl","I01Q"}, {"FWm","I01Q"}, {"FWn","I01Q"}, {"FWo","I01Q"}, {"FWp","I01Q"}, {"FWq","I01Q"}, {"FWr","I01Q"},
{"FWs","I07C"}, {"FWt","I07C"}, {"FWu","I07C"}, {"FWv","I07C"}, {"FWw","I0ON"}, {"FXA","I01T"}, {"FXC","I0B8"}, {"FXD","I0B8"},
{"FXE","I0B8"}, {"FXF","I0B8"}, {"FXG","I0B8"}, {"FXH","I0ET"}, {"FXI","I0ET"}, {"FXJ","I0ET"}, {"FXK","I0ET"}, {"FXL","I02L"},
{"FXM","I02L"}, {"FXN","I02L"}, {"FXO","I02L"}, {"FXP","I030"}, {"FXQ","I030"}, {"FXR","I030"}, {"FXS","I030"}, {"FXT","I030"},
{"FXU","I030"}, {"FXV","I030"}, {"FYc","I0FD"}, {"FaW","I0FD"}, {"Fb0","I0FD"}, {"Fb3","I0PA"}, {"Fb4","I0PA"}, {"Fb6","I0PA"},
{"Fb7","I0PA"}, {"Fb8","I0PA"}, {"Fb9","I0PA"}, {"Fc6","I0FD"}, {"FcA","I0PA"}, {"Fca","I005"}, {"Fe1","I05E"}, {"Fex","I0P9"},
{"FgD","I0FD"}, {"FgG","I0GB"}, {"FgH","I0GB"}, {"Fhs","I0FD"}, {"Fk0","I0BD"}, {"Fk1","I0BD"}, {"Fk2","I0BD"}, {"Fk3","I0BD"},
{"Fk4","I0BD"}, {"Fk5","I0BD"}, {"Fk6","I0BD"}, {"Fk7","I0BD"}, {"Fk8","I0BD"}, {"Fk9","I0BD"}, {"FkE","I0AM"}, {"FkF","srbd"},
{"FkG","srbd"}, {"FkH","srbd"}, {"FkI","srbd"}, {"FkJ","srbd"}, {"FkK","srbd"}, {"FkL","I0QI"}, {"FkM","I0QI"}, {"FkO","I0AL"},
{"FkP","I0AL"}, {"FkQ","I0AL"}, {"FkR","I0AL"}, {"FkS","I0AL"}, {"FkT","I0AL"}, {"FkU","I0AL"}, {"FkV","I0AL"}, {"FkW","I0GM"},
{"FkX","I0GM"}, {"FkY","I0GM"}, {"FkZ","I0GM"}, {"Fka","I0NT"}, {"Fkb","I0NT"}, {"Fkc","I0NS"}, {"Fkd","I0NS"}, {"Fke","I026"},
{"Fkf","I026"}, {"Fkg","I078"}, {"Fkh","I078"}, {"Fki","I078"}, {"Fkj","I00R"}, {"Fkk","I00R"}, {"Fkl","rlif"}, {"Fkm","rlif"},
{"Fkn","rlif"}, {"Fko","rlif"}, {"Fkp","rlif"}, {"Fkq","rlif"}, {"Fkr","rlif"}, {"Fks","rlif"}, {"Fkt","rlif"}, {"Fku","rlif"},
{"Fkv","rlif"}, {"Fkw","rlif"}, {"Fkx","rlif"}, {"Fky","I0BD"}, {"Fkz","I0BD"}, {"FlA","I0BD"}, {"FlB","I0BD"}, {"FlC","I0BD"},
{"FlD","I0BD"}, {"FlE","I02R"}, {"FlF","I02R"}, {"FlG","I02R"}, {"FlH","I02R"}, {"FlI","I02R"}, {"FlJ","I02R"}, {"FlK","I02R"},
{"FlL","I02R"}, {"FlM","I02R"}, {"FlO","I0N3"}, {"FlP","I0N3"}, {"FlQ","I0N3"}, {"FlR","sor5"}, {"Flb","sor5"}, {"Flc","sor5"},
{"Fld","sor5"}, {"Flh","sor5"}, {"FoK","I0R5"}, {"FpB","I0FD"}, {"Fr3","I0FL"}, {"Fr4","I0FM"}, {"Fr5","I0K0"}, {"Fr6","ssan"},
{"Fr7","ssan"}, {"Fr8","ssan"}, {"Fr9","I02I"}, {"FrQ","woms"}, {"Frf","I04X"}, {"Frg","I04X"}, {"Frh","I04X"}, {"Fri","I04X"},
{"Frj","moon"}, {"Frk","I0FJ"}, {"Frl","I0N8"}, {"Frm","I0N8"}, {"Frp","tsct"}, {"Frq","I0N8"}, {"Frs","I0LG"}, {"Frv","I0LG"},
{"Frw","I0LG"}, {"Frx","I0LG"}, {"Fry","I0LG"}, {"Fs0","horl"}, {"Fs1","horl"}, {"Fs2","horl"}, {"Fs3","thdm"}, {"Fs4","thdm"},
{"Fs5","thdm"}, {"Fs6","arsh"}, {"Fs7","arsh"}, {"Fs8","arsh"}, {"Fs9","sor3"}, {"FsA","I02I"}, {"FsB","I02I"}, {"FsC","I02I"},
{"FsD","I02I"}, {"FsE","I02I"}, {"FsF","I02I"}, {"FsG","I02I"}, {"FsH","I02I"}, {"FsI","I02I"}, {"FsJ","I02I"}, {"FsK","I02I"},
{"FsL","I02I"}, {"FsM","I02I"}, {"FsN","I09K"}, {"FsO","I09K"}, {"FsP","I09K"}, {"FsQ","I09K"}, {"FsR","I09K"}, {"FsS","I09K"},
{"FsT","I07I"}, {"FsU","I07J"}, {"FsV","ajen"}, {"FsW","bgst"}, {"FsX","shcw"}, {"FsY","I080"}, {"FsZ","I081"}, {"Fsa","gmfr"},
{"Fsd","sehr"}, {"Fse","sehr"}, {"Fsf","sehr"}, {"Fsg","I067"}, {"Fsh","I0JB"}, {"Fsi","rnec"}, {"Fsj","kymn"}, {"Fsk","kymn"},
{"Fsl","kymn"}, {"Fsm","kymn"}, {"Fsn","kymn"}, {"Fso","kymn"}, {"Fsq","I0H2"}, {"Fsr","tlum"}, {"Fss","afac"}, {"Fst","afac"},
{"Fsu","tgxp"}, {"Fsv","gobm"}, {"Fsw","gobm"}, {"Fsx","gobm"}, {"Fsy","gobm"}, {"Fsz","gobm"}, {"FtA","sor3"}, {"FtB","rat3"},
{"FtC","rat3"}, {"FtD","rat3"}, {"FtE","rat3"}, {"FtF","I0DX"}, {"FtG","I0DX"}, {"FtH","I0DX"}, {"FtI","I0DX"}, {"FtJ","I0DX"},
{"FtK","I0DX"}, {"FtL","I0DX"}, {"FtM","I0DX"}, {"FtN","I0DX"}, {"FtO","I0DX"}, {"FtP","I0DX"}, {"FtQ","I0DX"}, {"FtR","I0DX"},
{"FtS","I0DX"}, {"FtT","I0DX"}, {"FtU","I0CN"}, {"FtV","I0CN"}, {"FtW","I0E0"}, {"FtX","I0E0"}, {"FtY","I0E0"}, {"FtZ","I0E0"},
{"Fta","I0E0"}, {"Ftb","I0E0"}, {"Ftc","I0E0"}, {"Ftd","I0E0"}, {"Fte","I0E0"}, {"Ftf","I0E0"}, {"Ftg","I0E0"}, {"Fth","I0E0"},
{"Fti","I0E0"}, {"Ftj","I0E0"}, {"Ftk","I0E0"}, {"FvT","I04X"}, {"FvU","I04X"}, {"FvV","I04X"}, {"FvW","I04X"}, {"FvX","I04X"},
{"FwL","I04V"}, {"FwM","I04V"}, {"FwN","I04V"}, {"FwO","I04V"}, {"FwP","I04V"}, {"FwQ","I04V"}, {"Fy4","woms"}, {"Fy5","woms"},
{"Fy7","woms"}, {"Fy8","woms"}, {"FyA","I04X"}, {"FyB","I04X"}, {"FyC","I04X"}, {"Fz3","I04U"}, {"Fz4","I04U"}, {"Fz5","I04U"},
{"Fz6","I04U"}, {"Fzk","I0J5"}, {"Fzy","woms"}, {"G02","I0PX"}, {"G0P","brac"}, {"G10","I0C9"}, {"G14","I01P"}, {"G15","I02X"},
{"G16","I0CT"}, {"G17","I02Y"}, {"G18","I01W"}, {"G1Z","I03S"}, {"G1b","I037"}, {"G1k","I0KV"}, {"G1u","dust"}, {"G1w","I09C"},
{"G1x","mlst"}, {"G1y","I0A6"}, {"G20","I018"}, {"G21","I04H"}, {"G2K","engs"}, {"G2L","I0RK"}, {"G2b","hbth"}, {"G3b","I0NG"},
{"G3g","I0LT"}, {"G3r","I0B2"}, {"G44","I07F"}, {"G45","I01R"}, {"G46","I02A"}, {"G4b","I07D"}, {"G4c","bzbe"}, {"G4d","I0OI"},
{"G4e","I0EJ"}, {"G4f","I0EI"}, {"G4g","I0A2"}, {"G4h","I076"}, {"G4i","I010"}, {"G4j","I02Z"}, {"G5F","I028"}, {"G5G","I00H"},
{"G5H","I0AX"}, {"G5I","I01Q"}, {"G5J","I0B8"}, {"G5K","I02L"}, {"G5L","I030"}, {"G6L","rlif"}, {"G6x","I04X"}, {"G7B","woms"},
{"G7H","I04V"}, {"G7O","I0JI"}, {"G81","I0N9"}, {"G82","I079"}, {"G86","shea"}, {"G88","I005"}, {"G8F","I0L5"}, {"G8L","I098"},
{"G8M","kpin"}, {"G8O","rat3"}, {"G8P","I020"}, {"G8Q","I0A5"}, {"G8Z","I0N3"}, {"G8a","tgxp"}, {"G8b","I0P4"}, {"G8d","I09M"},
{"G9C","rhe1"}, {"G9E","I0B4"}, {"G9F","ward"}, {"G9G","I01S"}, {"G9H","I01Z"}, {"G9I","I00F"}, {"G9K","dkfw"}, {"G9L","sor8"},
{"G9Q","I0OH"}, {"G9T","I0LV"}, {"G9U","I0OF"}, {"G9V","I0P8"}, {"G9W","I00Q"}, {"G9X","I0EY"}, {"G9Y","I0C3"}, {"G9Z","jdrn"},
{"G9a","I0ND"}, {"G9i","wtlg"}, {"G9k","I0NE"}, {"G9l","I07C"}, {"G9m","I0DA"}, {"G9n","I02K"}, {"G9o","I01J"}, {"G9p","I01V"},
{"G9t","I0C2"}, {"G9v","evtl"}, {"G9z","I023"}, {"GC0","I0L5"}, {"GCU","I0PL"}, {"GD0","I0OC"}, {"GD1","I0OC"}, {"GD2","arsh"},
{"GD3","arsh"}, {"GD4","arsh"}, {"GDI","I00L"}, {"GDJ","I00L"}, {"GDK","I00L"}, {"GDL","I00L"}, {"GDO","I0BR"}, {"GDP","I0Q4"},
{"GDQ","I0Q4"}, {"GDR","I0Q4"}, {"GDS","I0Q4"}, {"GDT","I0Q4"}, {"GDU","I0Q4"}, {"GDV","I0Q4"}, {"GDW","I0Q4"}, {"GDX","I098"},
{"GDY","kpin"}, {"GDZ","kpin"}, {"GDa","kpin"}, {"GDb","kpin"}, {"GDc","ratc"}, {"GDd","ratc"}, {"GDe","ratc"}, {"GDf","ratc"},
{"GDg","rat3"}, {"GDh","rat3"}, {"GDi","rat3"}, {"GDj","rat3"}, {"GDk","I020"}, {"GDl","I020"}, {"GDm","I020"}, {"GDn","I020"},
{"GDo","I0A5"}, {"GDp","I0A5"}, {"GDq","I0A5"}, {"GDr","I022"}, {"GDs","I022"}, {"GDt","I022"}, {"GDu","sorf"}, {"GDy","I0OC"},
{"GDz","I0OC"}, {"GE1","tsct"}, {"GE3","shas"}, {"GE4","shas"}, {"GE5","shas"}, {"GE6","shas"}, {"GE7","shas"}, {"GE8","shas"},
{"GE9","I0FH"}, {"GEJ","pgin"}, {"GEK","pgin"}, {"GEL","pgin"}, {"GEM","pgin"}, {"GEN","pgin"}, {"GEO","pams"}, {"GEP","I0JB"},
{"GEQ","I0JB"}, {"GER","I0JB"}, {"GES","I0JB"}, {"GET","I0JB"}, {"GEU","I0N3"}, {"GEV","I0N3"}, {"GEW","I0N3"}, {"GEX","I0N3"},
{"GEY","tgxp"}, {"GEZ","tgxp"}, {"GEa","tgxp"}, {"GEb","tgxp"}, {"GEc","tgxp"}, {"GEd","I0P4"}, {"GEe","I0P4"}, {"GEf","I0P4"},
{"GEg","I0P4"}, {"GEh","I0P4"}, {"GEi","I0P4"}, {"GEj","I0P4"}, {"GEk","I0P4"}, {"GEl","I015"}, {"GEm","I015"}, {"GEn","I015"},
{"GEo","I09M"}, {"GEp","I01L"}, {"GEq","I01L"}, {"GEr","I01L"}, {"GEs","I0N4"}, {"GEt","I0N4"}, {"GEu","I0N4"}, {"GEv","I0N4"},
{"GEw","I0N4"}, {"GEx","I0N4"}, {"GEy","tsct"}, {"GF0","I09K"}, {"GF1","I09K"}, {"GF2","I09K"}, {"GF9","I0AY"}, {"GFA","I0FH"},
{"GFB","I0FH"}, {"GFC","I0FH"}, {"GFD","I0FH"}, {"GFE","I0FH"}, {"GFF","I0FH"}, {"GFG","I0FH"}, {"GFH","I0FH"}, {"GFI","I0FH"},
{"GFJ","I0FH"}, {"GFK","I0FH"}, {"GFL","I0FH"}, {"GFM","I0FH"}, {"GFN","wneu"}, {"GFO","wneu"}, {"GFP","wneu"}, {"GFQ","wneu"},
{"GFR","wneu"}, {"GFS","wneu"}, {"GFT","I0FI"}, {"GFU","I0FI"}, {"GFV","I0FI"}, {"GFW","I0FI"}, {"GFX","I0FI"}, {"GFY","I0FI"},
{"GFZ","plcl"}, {"GFa","plcl"}, {"GFb","plcl"}, {"GFc","plcl"}, {"GFd","plcl"}, {"GFe","plcl"}, {"GFf","I0MY"}, {"GFg","I0MY"},
{"GFh","I0MY"}, {"GFi","I0MY"}, {"GFj","I0MY"}, {"GFk","I0MY"}, {"GFl","I0N7"}, {"GFm","I0N7"}, {"GFn","I0N7"}, {"GFo","I0N7"},
{"GFp","I0N7"}, {"GFq","I0N8"}, {"GFr","I0N8"}, {"GFs","I0N8"}, {"GFt","I0N8"}, {"GFu","I0N8"}, {"GFv","I09K"}, {"GFw","I09K"},
{"GFx","I09K"}, {"GFy","I09K"}, {"GFz","I09K"}, {"GG0","I0N9"}, {"GG1","I0N9"}, {"GG2","I079"}, {"GG3","I079"}, {"GG4","I079"},
{"GG5","I079"}, {"GG6","I079"}, {"GG7","I079"}, {"GG8","I0P9"}, {"GG9","I0P9"}, {"GGA","I0AY"}, {"GGB","I0AY"}, {"GGC","I0AY"},
{"GGD","rde4"}, {"GGE","rde4"}, {"GGF","rde4"}, {"GGG","rde4"}, {"GGO","I096"}, {"GGQ","flag"}, {"GGX","flag"}, {"GGY","kybl"},
{"GGZ","kybl"}, {"GGa","kybl"}, {"GGb","kybl"}, {"GGc","kybl"}, {"GGd","kybl"}, {"GGe","kybl"}, {"GGf","kybl"}, {"GGg","kybl"},
{"GGh","I0JY"}, {"GGi","I0JY"}, {"GGj","I0JY"}, {"GGk","I0JY"}, {"GGl","I0JY"}, {"GGm","I0JY"}, {"GGq","I0E3"}, {"GGr","I0E3"},
{"GGs","I0E3"}, {"GGt","I0E3"}, {"GGu","I0E3"}, {"GGv","I0E3"}, {"GGw","I0N9"}, {"GGx","I0N9"}, {"GGy","I0N9"}, {"GGz","I0N9"},
{"GH0","I00R"}, {"GH1","I00R"}, {"GH2","rhe1"}, {"GH3","lhst"}, {"GH4","lhst"}, {"GH5","lhst"}, {"GH6","I0B4"}, {"GH7","I0B4"},
{"GH8","I0B4"}, {"GH9","I0B4"}, {"GHA","I0P9"}, {"GHB","I0P9"}, {"GHC","I0P9"}, {"GHD","I0P9"}, {"GHF","I0PA"}, {"GHH","I0PA"},
{"GHL","shea"}, {"GHM","shea"}, {"GHN","shea"}, {"GHO","shea"}, {"GHP","shea"}, {"GHQ","shea"}, {"GHR","shea"}, {"GHS","shea"},
{"GHT","shea"}, {"GHU","shea"}, {"GHY","I005"}, {"GHZ","I005"}, {"GHa","I005"}, {"GHb","I005"}, {"GHc","I005"}, {"GHd","I005"},
{"GHe","I005"}, {"GHf","I0LK"}, {"GHg","I0LK"}, {"GHh","I0LK"}, {"GHi","I0LK"}, {"GHj","I0LK"}, {"GHk","I02R"}, {"GHl","I02R"},
{"GHm","I02R"}, {"GHn","I02R"}, {"GHo","I02R"}, {"GHp","I02R"}, {"GHq","I02R"}, {"GHr","I02R"}, {"GHt","I00R"}, {"GHu","I00R"},
{"GHv","I00R"}, {"GHw","I00R"}, {"GHx","I00R"}, {"GHy","I00R"}, {"GHz","I00R"}, {"GI0","I017"}, {"GI1","I017"}, {"GI2","I017"},
{"GI3","I017"}, {"GI4","I017"}, {"GIA","ward"}, {"GIB","I01S"}, {"GIC","I01S"}, {"GID","I01S"}, {"GIE","I01S"}, {"GIF","I01S"},
{"GIG","I01Z"}, {"GIH","I01Z"}, {"GII","I01Z"}, {"GIJ","I00F"}, {"GIK","I00F"}, {"GIL","I00F"}, {"GIM","I00F"}, {"GIS","dkfw"},
{"GIT","dkfw"}, {"GIU","dkfw"}, {"GIV","dkfw"}, {"GIW","dkfw"}, {"GIX","dkfw"}, {"GIY","dkfw"}, {"GIZ","dkfw"}, {"GIa","sor8"},
{"GIb","sor8"}, {"GIc","sor8"}, {"GId","sor8"}, {"GIg","I0DN"}, {"GIh","I0DN"}, {"GIi","I0DN"}, {"GIj","I0DN"}, {"GIk","I0DO"},
{"GIl","I0DO"}, {"GIm","I0DO"}, {"GIn","I0DO"}, {"GIo","I0DO"}, {"GIp","I0DO"}, {"GIq","I0DO"}, {"GIr","rres"}, {"GIs","I0OH"},
{"GIt","I0OH"}, {"GIu","I0OH"}, {"GIv","I0OH"}, {"GIw","I0OH"}, {"GIx","I0OH"}, {"GIy","I0OH"}, {"GIz","I017"}, {"GJ0","rump"},
{"GJ1","rump"}, {"GJ2","rump"}, {"GJ3","rump"}, {"GJ4","rump"}, {"GJ5","I0IS"}, {"GJ6","I0IS"}, {"GJ7","I0IS"}, {"GJ8","wtlg"},
{"GJ9","wtlg"}, {"GJB","I0LV"}, {"GJC","I0OF"}, {"GJD","I0OF"}, {"GJE","I0OF"}, {"GJF","I0OF"}, {"GJG","I0OF"}, {"GJH","I0P8"},
{"GJI","I0P8"}, {"GJJ","I0P8"}, {"GJK","I0P8"}, {"GJL","I0P8"}, {"GJM","I0P8"}, {"GJN","I0P8"}, {"GJO","I00Q"}, {"GJP","I00Q"},
{"GJQ","I00Q"}, {"GJR","I00Q"}, {"GJS","I0EY"}, {"GJT","I0EY"}, {"GJU","I0EY"}, {"GJV","I0EY"}, {"GJW","I0C3"}, {"GJX","I0C3"},
{"GJY","I0C3"}, {"GJZ","I0C3"}, {"GJd","jdrn"}, {"GJe","jdrn"}, {"GJf","jdrn"}, {"GJg","I0ND"}, {"GJh","I0ND"}, {"GJi","I0ND"},
{"GJj","I0ND"}, {"GJn","ktrm"}, {"GJq","I0B6"}, {"GJr","ram2"}, {"GJs","ram2"}, {"GJt","ram2"}, {"GJu","ram2"}, {"GJv","ram2"},
{"GJw","ram2"}, {"GJx","rump"}, {"GJy","rump"}, {"GJz","rump"}, {"GK0","I01J"}, {"GK2","I01V"}, {"GK3","I01V"}, {"GK4","I01V"},
{"GK5","I01V"}, {"GK6","I01V"}, {"GK7","I01V"}, {"GK8","tpow"}, {"GK9","tpow"}, {"GKF","sprn"}, {"GKG","sprn"}, {"GKJ","I0NE"},
{"GKK","I0NE"}, {"GKL","I0NE"}, {"GKM","I0NE"}, {"GKN","I0NE"}, {"GKO","I07C"}, {"GKP","I07C"}, {"GKQ","I07C"}, {"GKR","I07C"},
{"GKS","I07C"}, {"GKe","I0DA"}, {"GKf","I0DA"}, {"GKg","I0DA"}, {"GKh","I0DA"}, {"GKi","I0DA"}, {"GKj","I0DA"}, {"GKk","I0DA"},
{"GKl","I0DA"}, {"GKm","I0DA"}, {"GKn","I0DA"}, {"GKo","I02K"}, {"GKp","I02K"}, {"GKq","I02K"}, {"GKr","I02K"}, {"GKs","I02K"},
{"GKt","I02K"}, {"GKu","I02K"}, {"GKv","I02K"}, {"GKw","I02K"}, {"GKx","I02K"}, {"GKy","I01J"}, {"GKz","I01J"}, {"GL0","I0E1"},
{"GL1","I0E1"}, {"GL2","I0E1"}, {"GL3","I0E1"}, {"GL4","I0E1"}, {"GL5","I0E1"}, {"GL9","ocor"}, {"GLA","tpow"}, {"GLB","tpow"},
{"GLE","I0C2"}, {"GLF","I0C2"}, {"GLG","I0C2"}, {"GLH","ssil"}, {"GLI","ssil"}, {"GLJ","ssil"}, {"GLK","evtl"}, {"GLL","evtl"},
{"GLM","evtl"}, {"GLN","I0C5"}, {"GLO","I0C5"}, {"GLP","I0C5"}, {"GLR","srtl"}, {"GLS","I023"}, {"GLT","I023"}, {"GLU","I023"},
{"GLi","rots"}, {"GLy","I0E1"}, {"GM0","I0P5"}, {"GM1","I0P5"}, {"GM2","I0P5"}, {"GM3","I0P5"}, {"GM4","I0P5"}, {"GM5","I0P5"},
{"GM6","I00J"}, {"GM7","I00J"}, {"GM8","I00J"}, {"GM9","I00J"}, {"GMA","ocor"}, {"GMB","ocor"}, {"GMC","ocor"}, {"GMD","ocor"},
{"GME","ocor"}, {"GMF","ocor"}, {"GMG","ocor"}, {"GMH","ocor"}, {"GMI","ocor"}, {"GMJ","ocor"}, {"GMK","ocor"}, {"GML","ocor"},
{"GMM","ocor"}, {"GMN","I03A"}, {"GMO","I03A"}, {"GMP","I03A"}, {"GMU","I0P6"}, {"GMV","I0P6"}, {"GMW","I0P6"}, {"GMX","I0P6"},
{"GMY","I0P6"}, {"GMZ","I0P6"}, {"GMa","I0P6"}, {"GMb","I0P6"}, {"GMc","I0P6"}, {"GMd","I0P6"}, {"GMq","I0JS"}, {"GMr","I0JS"},
{"GMs","I0JS"}, {"GMt","I0JS"}, {"GMy","I0P5"}, {"GN0","I0EE"}, {"GN1","I0EE"}, {"GN2","I0EE"}, {"GN4","I0EE"}, {"GN5","I0EE"},
{"GN9","shhn"}, {"GNA","I00J"}, {"GNB","I00J"}, {"GNC","I0OC"}, {"GND","I0OC"}, {"GNE","I0OC"}, {"GNF","I0OC"}, {"GNG","I014"},
{"GNH","I014"}, {"GNI","I014"}, {"GNJ","I0GR"}, {"GNL","I0GR"}, {"GNM","I0GR"}, {"GNN","I0GR"}, {"GNO","I0GR"}, {"GNP","I0GR"},
{"GNQ","I0GR"}, {"GNR","I01X"}, {"GNT","I01X"}, {"GNU","I01X"}, {"GNV","I01X"}, {"GNW","I01X"}, {"GNX","I01X"}, {"GNY","I01X"},
{"GNZ","I0D2"}, {"GNa","I0D2"}, {"GNb","I0D2"}, {"GNc","I0N1"}, {"GNd","I00Z"}, {"GNe","I00Z"}, {"GNf","I00Z"}, {"GNg","I00Z"},
{"GNh","I00Z"}, {"GNi","I02H"}, {"GNj","I02H"}, {"GNk","I02H"}, {"GNl","I0NP"}, {"GNm","I0NP"}, {"GNn","I0NP"}, {"GNo","I0NP"},
{"GNp","I0NP"}, {"GNq","oflg"}, {"GNr","oflg"}, {"GNs","oflg"}, {"GNt","oflg"}, {"GNu","oflg"}, {"GNw","I0EX"}, {"GNx","I0EX"},
{"GNy","I0EX"}, {"GNz","I0EX"}, {"GO0","fgfh"}, {"GO1","fgfh"}, {"GO2","fgfh"}, {"GO3","fgfh"}, {"GO4","fgfh"}, {"GO5","fgfh"},
{"GO6","fgfh"}, {"GO7","fgfh"}, {"GOH","shhn"}, {"GOz","fgfh"}, {"GS0","I0MA"}, {"GS1","I0MB"}, {"GS2","I0MC"}, {"GS3","I0GW"},
{"GS4","I0MD"}, {"GS5","I0PT"}, {"GS6","I0PT"}, {"GS7","I0PT"}, {"GS8","I0PT"}, {"GS9","I0PS"}, {"GSR","I0RU"}, {"GST","I0HC"},
{"GSb","I0G5"}, {"GSc","I0G6"}, {"GSd","I0FZ"}, {"GSe","I0G7"}, {"GSf","I0GA"}, {"GSg","I0G9"}, {"GSh","I0G8"}, {"GSi","I0M7"},
{"GSj","I0QH"}, {"GSk","I02S"}, {"GSl","I0FU"}, {"GSm","I0FV"}, {"GSn","I0FW"}, {"GSo","I0FX"}, {"GSp","I0FY"}, {"GSq","I0G0"},
{"GSr","I0G1"}, {"GSs","I0G2"}, {"GSt","I0G3"}, {"GSu","I0G4"}, {"GSv","I0GV"}, {"GSw","I0GT"}, {"GSx","I0GU"}, {"GSy","I0M8"},
{"GSz","I0M9"}, {"GT0","I0RB"}, {"GT1","I0RB"}, {"GT2","I0RB"}, {"GT3","I0RB"}, {"GT4","I0JN"}, {"GT5","I0JN"}, {"GT6","I0JN"},
{"GT7","I0JN"}, {"GT8","I0RI"}, {"GT9","I0RI"}, {"GTA","I0PS"}, {"GTB","I0PS"}, {"GTC","I0PS"}, {"GTD","I0PS"}, {"GTE","I0PS"},
{"GTF","I0PS"}, {"GTG","I0PS"}, {"GTH","I0PS"}, {"GTI","I0PS"}, {"GTJ","I0QC"}, {"GTK","I0QC"}, {"GTL","I0QC"}, {"GTM","I0QC"},
{"GTN","I0QC"}, {"GTO","I0QC"}, {"GTP","I0QC"}, {"GTQ","I0QC"}, {"GTR","I0QC"}, {"GTS","I0MU"}, {"GTT","I0MU"}, {"GTU","I0MU"},
{"GTV","I0MU"}, {"GTW","I0L3"}, {"GTX","I0L3"}, {"GTY","I0L3"}, {"GTZ","I0L3"}, {"GTa","I03Q"}, {"GTb","I03Q"}, {"GTc","I03Q"},
{"GTd","I03Q"}, {"GTe","I0LB"}, {"GTf","I0LB"}, {"GTg","I0LB"}, {"GTh","I0QK"}, {"GTi","I0QK"}, {"GTj","I0QK"}, {"GTk","I000"},
{"GTl","I000"}, {"GTm","I000"}, {"GTn","I000"}, {"GTo","I000"}, {"GTp","I000"}, {"GTq","I000"}, {"GTr","I0PI"}, {"GTs","I0PI"},
{"GTt","I0PI"}, {"GTu","I0PI"}, {"GTv","I0RB"}, {"GTw","I0RB"}, {"GTx","I0RB"}, {"GTy","I0RB"}, {"GTz","I0RB"}, {"GU0","I0S0"},
{"GU1","I0S0"}, {"GU2","I0S0"}, {"GU3","I0S0"}, {"GU4","I0FC"}, {"GU5","I0FC"}, {"GU6","I0FC"}, {"GU7","I0FC"}, {"GU8","I0FC"},
{"GU9","I0FC"}, {"GUA","I0RI"}, {"GUB","I03G"}, {"GUC","I03G"}, {"GUD","I03G"}, {"GUE","I03G"}, {"GUF","I0RV"}, {"GUG","I0RV"},
{"GUX","I0H6"}, {"GUY","I0H6"}, {"GUZ","I0H6"}, {"GUa","I0H6"}, {"GUb","I0H6"}, {"GUc","I0H6"}, {"GUd","I0H6"}, {"GUe","I0H6"},
{"GUh","I0H6"}, {"GUi","I0H6"}, {"GUj","I0EO"}, {"GUk","I0EO"}, {"GUl","I0EO"}, {"GUm","I0EO"}, {"GUn","I0EO"}, {"GUo","I0H8"},
{"GUp","I0H8"}, {"GUq","I0H8"}, {"GUr","I0H8"}, {"GUs","I0H8"}, {"GUt","I0HB"}, {"GUu","I0HB"}, {"GUv","I0MX"}, {"GUw","I0MX"},
{"GUx","I0S0"}, {"GUy","I0S0"}, {"GUz","I0S0"}, {"GVA","I0HI"}, {"GVB","I0HI"}, {"GVC","I0HJ"}, {"GVD","I0HJ"}, {"GVE","I0HJ"},
{"GVF","I0HJ"}, {"GVG","I0HJ"}, {"GVH","I0PU"}, {"GVI","I0PU"}, {"GVJ","I0PU"}, {"GVK","I0PU"}, {"GVL","I001"}, {"GVM","I001"},
{"GVN","I001"}, {"GVO","I001"}, {"GVP","I0I8"}, {"GVQ","I0I8"}, {"GVR","I0I8"}, {"GVS","I0I8"}, {"GVX","I0QL"}, {"GVY","I0QL"},
{"GVZ","I0QL"}, {"GVa","I0QL"}, {"GY9","I02R"}, 
{"G_A","I0P5"}, {"G_B","I00J"}, {"G_F","I0GR"}, {"G_H","I01X"}, {"G_I","I0D2"},
{"G_J","I0N1"}, {"G_K","I00Z"}, {"G_P","I0EE"}, {"G_T","I0EK"}, {"G_Z","fgfh"}, {"Gas","I0N8"}, {"Gaw","I0N8"}, {"GbD","I0LG"},
{"GbE","I0LG"}, {"GbF","I0LG"}, {"GbZ","I0N8"}, {"Gba","I0N8"}, {"Gbb","I0N8"}, {"Gbc","I0N8"}, {"Gbd","I0N8"}, {"Gbe","I0N8"},
{"Gbf","I0N8"}, {"Gbg","I0N8"}, {"Gbh","I0N8"}, {"Gbi","I0N8"}, {"Gd0","I01L"}, {"Gd1","I01L"}, {"Gd2","I01L"}, {"Gd3","I01L"},
{"Gd4","I01L"}, {"Gm0","I0GB"}, {"Gm1","I0GB"}, {"Gm2","I0GB"}, {"Gm3","I0GB"}, {"Gm4","I0GB"}, {"Gm5","I0GB"}, {"Gm6","I0GB"},
{"Gm7","I0GB"}, {"GmV","I00U"}, {"Gmg","I08Q"}, {"Gmp","I0GB"}, {"Gmq","I0GB"}, {"Gmr","I0GB"}, {"Gms","I0GB"}, {"Gmt","I0GB"},
{"Gmu","I0GB"}, {"Gmx","I0GB"}, {"Gmy","I0GB"}, {"Gmz","I0GB"}, {"GnA","I0GB"}, {"GnB","I0GB"}, {"GnC","I0GB"}, {"GnD","I0GB"},
{"GnE","I0GB"}, {"GnF","I0GB"}, {"GnG","I0GB"}, {"GnH","I0GB"}, {"GnL","I0GB"}, {"GnM","I0GB"}, {"GnN","I0GB"}, {"GnO","I0GB"},
{"GnP","I0GB"}, {"GnQ","I0GB"}, {"GnR","I0GB"}, {"GnS","I0GB"}, {"GnT","I0GB"}, {"GnU","I0GB"}, {"GnV","I0GB"}, {"Goh","srrc"},
{"Goi","ankh"}, {"Goj","mnst"}, {"Gol","I0CF"}, {"Gom","I0CF"}, {"Goo","pnvu"}, {"Gop","pnvu"}, {"Gq0","I04X"}, {"Gq9","I04X"},
{"GqK","I04V"}, {"GqL","I04V"}, {"GqM","I04V"}, {"GqZ","I04U"}, {"Gqa","I04U"}, {"Gqb","I04U"}, {"Gqk","I04U"}, {"Gql","I04U"},
{"Gqm","I04U"}, {"Gqy","I04X"}, {"Gqz","I04X"}, {"GrA","I04X"}, {"GrB","I04X"}, {"GrU","I04V"}, {"GrV","I04V"}, {"GrW","I04V"},
{"GrX","I04V"}, {"Grn","I04X"}, {"Gro","I04X"}, {"Grp","I04X"}, {"Gxk","I0SA"}, {"Gxl","I0SA"}, {"Gxm","I0SA"}, {"Gxn","I0SA"},
{"Gxo","I0SA"}, {"Gxp","I0SA"}, {"Gy2","I0PL"}, {"Gy3","I0PL"}, {"Gy4","I0PL"}, {"Gy5","I0PL"}, {"Gyd","I00Y"}, {"Gyi","I008"},
{"Gyj","I008"}, {"Gyk","I008"}, {"Gyt","I0PL"}, {"Gyu","I0PL"}, {"Gyv","I0PL"}, {"GzT","wolg"}, {"HA0","I0HB"}, {"HA1","I0MX"},
{"HA2","I0S0"}, {"HA3","I0FC"}, {"HA4","I0HI"}, {"HA5","I0HJ"}, {"HA6","I0PU"}, {"HA7","I001"}, {"HA8","I0I8"}, {"HAF","I0GC"},
{"HAG","I0GI"}, {"HAH","I0FT"}, {"HAI","I0GF"}, {"HAJ","I0ID"}, {"HAK","I0HM"}, {"HAL","I0IC"}, {"HAM","I0H3"}, {"HAN","I0HF"},
{"HAO","I0H4"}, {"HAP","I0H5"}, {"HAQ","I0HE"}, {"HAR","I0OY"}, {"HAV","I02E"}, {"HAW","I02D"}, {"HAX","I002"}, {"HAY","I02T"},
{"HAb","I0PT"}, {"HAc","I0P7"}, {"HAd","I0PS"}, {"HAe","I0QC"}, {"HAf","I0MU"}, {"HAg","I0L3"}, {"HAh","I03Q"}, {"HAi","I03T"},
{"HAj","I03U"}, {"HAk","I0LB"}, {"HAl","I0QK"}, {"HAm","I000"}, {"HAn","I0PI"}, {"HAo","I0RB"}, {"HAp","I0Q0"}, {"HAq","I0JN"},
{"HAr","I0RI"}, {"HAs","I03G"}, {"HAt","I0RV"}, {"HAx","I0H6"}, {"HAy","I0EO"}, {"HAz","I0H8"}, {"HBC","I0QL"}, {"HD9","I04V"},
{"HDk","srrc"}, {"HDl","ankh"}, {"HDm","mnst"}, {"HDn","I0CF"}, {"HDo","pnvu"}, {"HEC","I04U"}, {"HEE","I04U"}, {"HEH","I04X"},
{"HEJ","I04X"}, {"HER","I04X"}, {"HFO","I0SA"}, {"HFV","I00Y"}, {"HFY","I008"}, {"Q6","I02T"}, {"ZD","I00R"}, {"config","I0PL"},
{"ip","I0FD"},
};
static const char* const kClass[] = {"-", "Alchemist", "Assassin", "Berserker", "Blaster", "Blood Weaver", "Bow Master", "Brave Crab", "Castle Avalon Gatekeeper", "Crusader", "Dark Knight", "Demon", "Duchy of Wallachia Count", "Elementalist", "Fighter", "Fox", "Frostspider Queen", "Gunner", "Hermit", "Knight", "Lancer", "Lightseeker", "Little Demon", "Mage (Arcane)", "Mage (Fire)", "Mage (Lightning)", "Mage (Water)", "Mage (Wind)", "Martial Artist", "Merchant", "Paladin", "Phantom Blade", "Priest", "Prius Guard Captain", "Reaper", "Shooter", "Shrine Priestess", "Small Ghost", "Sniper", "Soul Weaver", "Sword Enchanter", "Sword Saint", "Swordsman", "Thunderer", "Trickster", "Warlock", "Witch"};
struct ClsRow { char type[5]; unsigned char cls; };
static const ClsRow kCls[] = {
{"H000",19}, {"H001",42}, {"H002",26}, {"H003",30}, {"H004",2}, {"H005",24}, {"H006",23}, {"H007",32}, {"H008",39}, {"H009",13},
{"H00D",28}, {"H00E",28}, {"H00F",12}, {"H00G",33}, {"H00H",3}, {"H00J",45}, {"H00K",35}, {"H00O",21}, {"H00Q",0}, {"H00U",36},
{"H00V",8}, {"H00X",10}, {"H00Z",6}, {"H011",43}, {"H012",42}, {"H013",32}, {"H015",38}, {"H019",41}, {"H01F",16}, {"H01H",43},
{"H01I",1}, {"H01N",27}, {"H01Q",41}, {"H01U",4}, {"H01V",9}, {"H01W",11}, {"H01X",23}, {"H01Z",9}, {"H020",39}, {"H021",25},
{"H022",27}, {"H023",43}, {"H025",13}, {"H026",2}, {"H027",35}, {"H028",3}, {"H02A",13}, {"H02B",1}, {"H02D",10}, {"H02E",38},
{"H02F",31}, {"H02G",19}, {"H02H",10}, {"H02I",42}, {"H02J",43}, {"H02K",30}, {"H02M",5}, {"H02N",9}, {"H02O",6}, {"H02P",2},
{"H02Q",24}, {"H02R",24}, {"H02S",28}, {"H02U",9}, {"H02V",22}, {"H02W",45}, {"H02X",10}, {"H02Y",2}, {"H02Z",3}, {"H030",28},
{"H032",26}, {"H033",35}, {"H036",20}, {"H037",1}, {"H038",3}, {"H039",19}, {"H03A",43}, {"H03B",26}, {"H03C",9}, {"H03D",3},
{"H03E",28}, {"H03G",19}, {"H03H",39}, {"H03J",28}, {"H03L",45}, {"H03M",39}, {"H03N",22}, {"H03O",19}, {"H03P",26}, {"H03Q",20},
{"H03S",27}, {"H03T",35}, {"H03U",35}, {"H03V",30}, {"H03W",19}, {"H03X",3}, {"H03Y",20}, {"H03Z",9}, {"H040",43}, {"H041",28},
{"H043",2}, {"H044",6}, {"H045",38}, {"H046",46}, {"H047",35}, {"H048",24}, {"H049",26}, {"H04A",5}, {"H04B",27}, {"H04D",25},
{"H04E",23}, {"H04F",13}, {"H04G",32}, {"H04H",1}, {"H04I",39}, {"H04J",45}, {"H04K",45}, {"H04M",9}, {"H04N",42}, {"H04Q",29},
{"H04R",40}, {"H04S",34}, {"H04T",25}, {"H04U",32}, {"H04V",40}, {"H04W",29}, {"H04X",24}, {"H04Y",28}, {"H050",23}, {"H052",32},
{"H053",34}, {"H054",5}, {"H055",45}, {"H056",45}, {"H057",6}, {"H058",20}, {"H059",26}, {"H05A",34}, {"H05B",17}, {"H05C",17},
{"H05D",38}, {"H05E",19}, {"H05F",17}, {"H05H",5}, {"H05I",29}, {"H05J",30}, {"H05K",34}, {"H05L",43}, {"H05M",42}, {"H05N",40},
{"H05O",17}, {"H05Q",25}, {"H05R",27}, {"H05S",13}, {"H05T",31}, {"H05U",29}, {"H05V",34}, {"H05W",17}, {"H05Y",40}, {"H05Z",31},
{"H065",18}, {"H066",46}, {"H069",29}, {"H06A",26}, {"H06B",29}, {"H06C",31}, {"H06D",42}, {"H06E",27}, {"H06G",17}, {"H06H",35},
{"H06J",18}, {"H06K",17}, {"H06M",3}, {"H06N",5}, {"H06O",39}, {"H06P",46}, {"H06Q",6}, {"H06R",38}, {"H06X",45}, {"H06Y",45},
{"H06Z",40}, {"H070",46}, {"H071",18}, {"H072",29}, {"H073",30}, {"H074",46}, {"H075",18}, {"H076",14}, {"H07H",3}, {"H07I",30},
{"H07J",14}, {"H07L",30}, {"H07M",24}, {"H07N",19}, {"H07O",20}, {"H07Q",25}, {"H07R",1}, {"H07S",35}, {"H07T",13}, {"H07U",27},
{"H07X",44}, {"H07Y",44}, {"H07Z",27}, {"H082",14}, {"H084",14}, {"H085",44}, {"H086",44}, {"H08G",36}, {"H08H",15}, {"H08T",46},
{"H08U",1}, {"H08V",10}, {"H08W",34}, {"H08X",42}, {"H08Y",31}, {"H08Z",6}, {"H090",38}, {"H091",46}, {"H092",23}, {"H094",14},
{"H095",28}, {"H096",28}, {"H09A",36}, {"H09H",7}, {"H09J",39}, {"H09K",23}, {"H09M",21}, {"H09N",4}, {"H09O",9}, {"H09P",32},
{"H09Q",44}, {"H09R",44}, {"H09S",37}, {"H09T",36}, {"H09U",18}, {"H09Y",21}, {"H09Z",4}, {"H0A0",21}, {"H0A6",42}, {"H0A7",31},
{"H0A8",25}, {"H0AA",41}, {"Hblm",20}, {"Hmkg",10},
};
