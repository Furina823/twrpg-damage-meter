// made by make_shared.py from the map script
// 1. a buff that only carries a display ability: the item it belongs to
struct ByItem { const char ab[5], item[5]; char sure; };
static const ByItem kByItem[] = {
{"A04V","I09M",1}, {"A05D","I098",1}, {"A073","I088",1}, {"A07Y","clsd",0}, {"A08J","gobm",1}, {"A0B1","gfor",1}, {"A0CI","kpin",0}, {"A0CI","rat3",0},
{"A0F1","I02L",1}, {"A0HC","I0BR",1}, {"A0HF","I0C8",1}, {"A0HJ","I0C3",0}, {"A0HJ","I0OH",0}, {"A0HU","I0CP",1}, {"A0IR","I0CU",1}, {"A0IV","shea",1},
{"A0IZ","afac",1}, {"A0JA","I0N8",1}, {"A0JL","I032",1}, {"A0JQ","ward",1}, {"A0K2","I02I",1}, {"A0L5","I0LM",1}, {"A0LW","I01Y",1}, {"A0MC","I0D2",1},
{"A0MY","I024",1}, {"A0OJ","I02R",1}, {"A0P2","sehr",1}, {"A0P7","dthb",0}, {"A0P7","k3m1",0}, {"A0PD","sorf",1}, {"A0PP","I0AX",1}, {"A0QP","I0EH",0},
{"A0QP","jpnt",0}, {"A0QU","mlst",1}, {"A0R1","I03A",1}, {"A0R6","I0PS",0}, {"A0RF","k3m2",1}, {"A0RH","wtlg",1}, {"A0RJ","I0NC",0}, {"A0RJ","rde3",0},
{"A0RK","I01J",1}, {"A0RP","sor3",1}, {"A0RR","I0EX",1}, {"A0S8","I02Z",1}, {"A0SK","I0MZ",1}, {"A0SV","shea",1}, {"A0VB","esaz",1}, {"A0VK","I0ET",1},
{"A0VO","I079",1}, {"A0VP","I079",0}, {"A0VP","I0E3",0}, {"A0VP","I0N9",0}, {"A0WD","I0LG",1}, {"A11S","I0RB",0}, {"A123","I0DL",0}, {"A123","I0NM",0},
{"A12Z","I07D",1}, {"A144","I0PA",1}, {"A14Q","I037",1}, {"A14R","I0PP",1}, {"A16U","I0AU",1}, {"A18L","I023",1}, {"A18U","I0EJ",1}, {"A1AB","I0AX",1},
{"A1B8","sor8",1}, {"A1BV","I01N",1}, {"A1BW","I01M",1}, {"A1C1","I0AL",1}, {"A1C7","I017",1}, {"A1CN","I05G",1},};
// 2. bonuses added straight to a shared number. field: 1 skill damage, 2-7 fire water wind earth light dark, 8 crit chance, 9 crit damage, 10 periodic damage, 11 proc damage, 12 total damage, 13 skill amplification
// how: n count x step, m step from this count on, c step while the counter is not 0, r the array holds the value, b step per count of a buff of that item on the hero, a step while the hero has that ability, f step if it fits what is left, x takes what is left
struct SharedRow { unsigned char field; const char id[5]; char how; float step; const char *var, *idx, *flag; int flagVal, least; };
static const SharedRow kShared[] = {
{1,"srtl",'n',3,"AtX","","",0,1}, {1,"I0A6",'c',15,"Abx","","",0,1}, {1,"I0C9",'n',1,"APM","","",0,1}, {1,"I0DO",'n',1,"WT","","",0,1},
{1,"I0DO",'c',6,"Bmx","","",0,1}, {1,"I0D9",'c',10,"Bcg","","",0,1}, {1,"engs",'n',1.5f,"AcK","","",0,1}, {1,"iwbr",'c',7.5f,"BdL","","",0,1},
{1,"hbth",'n',1.5f,"AcZ","","",0,1}, {1,"I0NG",'c',12.5f,"BfD","","",0,1}, {1,"I0LT",'n',1.5f,"AQi","","",0,1}, {1,"I0FQ",'m',10,"AHE","","",0,10},
{1,"I0JB",'n',1,"AhA","","",0,1}, {1,"I0EE",'n',6,"bz","","uq",3,1}, {1,"I00X",'n',5,"bz","","uq",2,1}, {1,"ram3",'n',4,"bz","","uq",1,1},
{1,"I0EJ",'b',5,"FZ","","",0,1}, {1,"I0EI",'b',1.5f,"C8","","",0,1}, {1,"wtlg",'b',5,"","","FZ",2,1}, {1,"I0D2",'b',5,"","","CNd",0,1},
{1,"ratc",'f',5,"","","",0,1}, {1,"A0H0",'a',7.5f,"","","",0,1}, {1,"A0LR",'a',12,"","","",0,1}, {1,"A0G6",'a',10,"","","",0,1},
{1,"I0DR",'c',7,"BKD","","nT",'I0DR',1}, {1,"I02K",'n',1,"Aq","Mb","",0,1}, {2,"I02K",'n',0.3f,"Aq","Mb","",0,1}, {6,"I02K",'n',0.3f,"Aq","Mb","",0,1},
{2,"I02K",'c',10,"Mb","","",0,1}, {2,"I0DA",'c',10,"Nt","","",0,1}, {2,"axas",'c',5,"BJ4","","",0,1}, {2,"I0PN",'c',5,"BJ6","","",0,1},
{2,"I0NF",'c',7.5f,"BJ8","","",0,1}, {2,"I0JY",'r',1,"Bd0","","",0,1}, {2,"I0AW",'r',1,"BB2","","",0,1}, {2,"I02H",'r',1,"CGf","","",0,1},
{2,"shea",'r',1,"Aux","","",0,1}, {3,"shea",'r',1,"Auy","","",0,1}, {2,"I0EI",'b',0.5f,"C8","","",0,1}, {2,"I031",'r',1,"BAb","","",0,1},
{3,"I031",'r',1,"BAb","","",0,1}, {4,"I031",'r',1,"BAb","","",0,1}, {5,"I031",'r',1,"BAb","","",0,1}, {6,"I031",'r',1,"BAb","","",0,1},
{7,"I031",'r',1,"BAb","","",0,1}, {2,"I03A",'b',0.3f,"C8","","",0,1}, {3,"I03A",'b',0.3f,"C8","","",0,1}, {4,"I03A",'b',0.3f,"C8","","",0,1},
{5,"I03A",'b',0.3f,"C8","","",0,1}, {6,"I03A",'b',0.3f,"C8","","",0,1}, {7,"I03A",'b',0.3f,"C8","","",0,1}, {8,"I0EE",'n',6,"bz","","uq",3,1},
{8,"I00X",'n',5,"bz","","uq",2,1}, {8,"ram3",'n',4,"bz","","uq",1,1}, {8,"A05L",'b',6,"C8","","",0,1}, {8,"A13Q",'f',20,"","","",0,1},
{9,"jdrn",'r',1,"Bm2","","Bm0",0,1}, {9,"I0ND",'r',1,"Bm6","","Bm4",0,1}, {9,"I01U",'c',0.3f,"BFV","","",0,1}, {9,"I030",'r',1,"Bh1","","",0,1},
{10,"I01A",'n',2.5f,"Aq","J0","",0,1}, {11,"I09C",'c',10,"WR","","",0,1}, {11,"I010",'c',5,"BO","JN","",0,1}, {11,"I07F",'c',10,"CHK","","",0,1},
{11,"I0ET",'b',5,"C8","","",0,1}, {12,"A03D",'x',0,"","","",0,1}, {13,"A03D",'x',0,"","","",0,1},};
