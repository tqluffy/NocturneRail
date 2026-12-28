#pragma once
#include "game.hpp"
namespace rail {
struct Station {
    Text name, passenger, work, line, record, brief;
    int km;
};
constexpr Station stops[] = {
    {{L"灰港", L"Ash Quay"},
     {L"", L""},
     {L"", L""},
     {L"", L""},
     {L"我在退休那天收到一份电报。署名是程音，我死去十年的妹妹。",
      L"On my last shift a wire came from Yin, my sister. We buried her ten years ago."},
     {L"末班始发", L"Last departure"},
     0},
    {{L"雨庭旧城", L"Rain Court"},
     {L"林葵", L"Lin Kui"},
     {L"医生", L"Medic"},
     {L"我连值了四个夜班。带我到零号台，我可以替你包扎。",
      L"Four nights on duty. Take me to Dispatch and I'll tend your wounds."},
     {L"病历背面｜死人也会回来取药。别问他睡了多久，把热敏车票放进他的掌心。冷的手，压不出票孔。",
      L"Clinic note / The dead come back for their medicine. Never mind sleep. Put a thermal ticket in their "
      L"palm. Cold hands leave no punch."},
     {L"暴雨 · 药箱与医生", L"Rain / medicine and a medic"},
     12},
    {{L"炉口钢厂", L"Kiln Works"},
     {L"孟秋", L"Meng Qiu"},
     {L"钳工", L"Fitter"},
     {L"那炉火是我熄的。它照出的工人比花名册多一个。让我去修你的车。",
      L"I put the furnace out. It lit one more worker than we had on payroll. Let me fix your engine."},
     {L"工牌试验｜炉温七百度，复制品仍然没有热印。同一张票，冲孔机只认得活人的体温。",
      L"Furnace test / Even at 700 degrees the copy left no thermal mark. The punch only responds to a living "
      L"body."},
     {L"热浪 · 零件与钳工", L"Heat / parts and a fitter"},
     15},
    {{L"绯林哨所", L"Bloodwood"},
     {L"方禾", L"Fang He"},
     {L"护林员", L"Ranger"},
     {L"树根里全是纸。你听，是车票在响。我带了干粮，算我一份。",
      L"Paper in the roots. Hear that? Tickets rustling. I can forage for us."},
     {L"巡线图｜每两秒，树影就被印一次。向前跑，重影会断开。站着不动的人，最后粘成了检票机。",
      L"Patrol map / Every two seconds the forest prints its shadow. Run and the copies break apart. Those who "
      L"stayed fused into the Inspector."},
     {L"孢子 · 口粮与护林员", L"Spores / food and a ranger"},
     17},
    {{L"冻湖中继", L"Frost Relay"},
     {L"秦砾", L"Qin Li"},
     {L"电工", L"Electrician"},
     {L"湖面反着太阳，天上却没有。接上我的线，你的蓄电池还能多撑一程。",
      L"The lake reflects a sun that isn't there. Give me a wire and I'll keep the cells alive."},
     {L"声呐记录｜冰下传来两次相同的午钟。第二次响时，行驶的列车没有留下底片。闭塞器只会复制静止的东西。",
      L"Sonar / The same noon bell twice under the ice. The train left no negative on the second pass. The "
      L"block system can only copy what stays still."},
     {L"严寒 · 电池与电工", L"Frost / cells and an electrician"},
     13},
    {{L"零号调度", L"Dispatch Zero"},
     {L"祝眠", L"Zhu Mian"},
     {L"报务员", L"Operator"},
     {L"程音的求救只发了一秒。我听了十年。带上我，我来替她收尾。",
      L"Yin called for one second. I've listened for ten years. Take me. I'll sign off for her."},
     {L"事故单 "
      L"07｜司机程砚扳动旁路，程音留在那一秒。十年后，昼相所重启全网，地表的光全被送往那一个正午。签名是我的。",
      L"Report 07 / I threw the bypass. Yin was trapped in one second. Ten years later the Institute restarted "
      L"the grid. All sunlight now feeds that one noon. My signature is still wet."},
     {L"回声 · 母钟与旧档", L"Echo / master clock and files"},
     10},
    {{L"白昼终端", L"Daybreak"},
     {L"", L""},
     {L"", L""},
     {L"", L""},
     {L"程音｜哥，我叫你带人来，是因为每个活人都有不同的脉搏。两个人就能证明，下一秒真的来了。",
      L"Yin / I asked you to bring people because no two hearts beat alike. Two witnesses can prove another "
      L"second has passed."},
     {L"日光出口 · 检票机", L"Solar outlet / Inspector"},
     19},
    {{L"北桦编组场", L"Birch Yard"},
     {L"", L""},
     {L"", L""},
     {L"", L""},
     {L"调车单背面写着：隧道里有东西偷学敲门声。每个人都约好了，敲三声，只答两声。",
      L"On a shunter's slip. Something in the tunnel copies knocks. We agreed on three knocks, two in reply."},
     {L"北线 · 吊机与托运", L"North / crane and freight"},
     9},
    {{L"回声隧道", L"Echo Tunnel"},
     {L"", L""},
     {L"", L""},
     {L"", L""},
     {L"逐光蛾的翼膜里封着无数站牌，最近的一张写着你的名字。它把亮着的车窗当作太阳，追了整整十年。拾取翼膜，可"
      L"挡一次终端攻击。",
      L"A thousand signs in the moth's wing. The newest bears your name. It followed our lit windows for ten "
      L"years. Its membrane will block one hit at the terminus."},
     {L"减速过桥 · 逐光蛾", L"Slow bridge / moth"},
     13},
    {{L"灰隼驻地", L"Kestrel Fort"},
     {L"温鹭", L"Wen Lu"},
     {L"哨兵", L"Sentry"},
     {L"我守的是一座空营。撤退那晚，我把点名册藏在哨塔上。带我去地下找最后一个没应声的人。",
      L"I guard an empty post. I hid the roll above the yard. Take me below to find the last name that never "
      L"answered."},
     {L"岗哨名册｜最后一行写着苏芒。她把自己的影子留在实验室替她值班。两秒半后，影子会沿原路再走一遍。",
      L"Watch roll / Su Mang left a shadow in the lab to cover her shift. It walks her exact path two and a "
      L"half seconds late."},
     {L"军械库 · 搜索灯", L"Armoury / searchlight"},
     11},
    {{L"昼相所地下层", L"Noon Vault"},
     {L"苏芒", L"Su Mang"},
     {L"计时员", L"Timekeeper"},
     {L"我做过最残忍的事，是把程音的一秒剪成了无穷多份。你肯让我把它们还给她吗？",
      L"I cut one second of Yin's life into infinite copies. Will you let me give them back?"},
     {L"第十三秒｜试验中曾有十二次假日出。第十三次，七号车里两个人的脉搏把光送回了各地。先广播原始记录，再请哨"
      L"兵与计时员共同作证。",
      L"Second thirteen / Twelve false dawns. On the thirteenth, two pulses aboard No. 7 gave light back to "
      L"the towns. Broadcast the uncut log. Ask the sentry and timekeeper to testify."},
     {L"延时残影 · 守秒者", L"Time echoes / Keeper"},
     12},
    {{L"盐海水塔", L"Saltwater Spire"},
     {L"沙霁", L"Sha Ji"},
     {L"向导", L"Guide"},
     {L"风会把呼救声推往西边。东边那支车队还活着。让我上车，一起把他们带出沙海。",
      L"Wind pushes their voices west. The convoy is still alive east of here. Let me guide you. We can lead "
      L"them out together."},
     {L"值守簿｜风停时，旧乐园的摩天轮仍然转动。频段十位在下泵，个位刻在这本簿子的封底。",
      L"Log / The wheel spins even when the wind dies. Read the tens digit on the lower pump. The units digit "
      L"is on the back cover."},
     {L"热风 · 水塔与求救电台", L"Hot winds / distress radio"},
     14},
    {{L"月蚀乐园", L"Eclipse Park"},
     {L"罗絮", L"Luo Xu"},
     {L"索具师", L"Rigger"},
     {L"我一遍遍喊九号舱，是怕外面的人忘记这里还有人。把票根带回列车吧。",
      L"I kept calling out number nine so someone would remember we were here. Please take the ticket stub."},
     {L"检修单｜轮上只有八舱。第九舱藏在电台的回声里。乘上吊舱，在左、上、右三道金色扣环旁依次解锁。听到哨响时"
      L"留意红色标记。",
      L"Rigging note / Eight cars. The ninth hides in the radio echo. Board a car. Release the left, top and "
      L"right locks in order. Watch for red marks after the whistle."},
     {L"摩天轮 · 报幕人", L"Ferris wheel / Announcer"},
     10},
    {{L"中央枢纽", L"Central Exchange"},
     {L"祁远", L"Qi Yuan"},
     {L"总调度", L"Chief dispatcher"},
     {L"灯亮了，我却一直没敢发车。四张报失单里，有两个站你还没去过。带我一起去找他们。",
      L"The board is live. I still can't clear a train. Two missing reports came from stations you never saw. "
      L"Take me along."},
     {L"道岔日志｜无名站原来叫归潮。程音把整个站的名字从电网摘下，才让列车逃出那一秒。擦去名字的签字人是祁远。",
      L"Switch log / The lost stop was called Tidefall. Yin removed it from the grid so the train could escape "
      L"that second. Qi signed the order."},
     {L"升降机 · 联络专车", L"Lift / rescue shuttles"},
     8},
    {{L"断脊隧道", L"Spine Tunnel"},
     {L"石辛", L"Shi Xin"},
     {L"巡道工", L"Track walker"},
     {L"听轨者只听脚步。你把车拖回去，我来照看轮组。",
      L"The Rail Eater hears footfalls. Get the train together and I'll tend the wheels."},
     {L"断钩日志｜塌方前两秒，轨道上出现了另一列七号车。它的车钩没有断，车里却一个人都没有。",
      L"Two seconds before the collapse, another No. 7 appeared. Couplings intact. Every seat empty."},
     {L"分车事故 · 救援", L"Split train / rescue"},
     12}};
constexpr Text endings[] = {{L"黎明", L"First Light"},
                            {L"空车", L"Empty Car"},
                            {L"永动", L"Perpetual Motion"},
                            {L"归巢", L"Homecoming"},
                            {L"末班车", L"Last Train"},
                            {L"最后的司机", L"The Last Driver"},
                            {L"第十三秒", L"Second Thirteen"},
                            {L"回程灯火", L"Lights on the Return"},
                            {L"归潮", L"Tidefall"}};
constexpr Text epilogues[] = {
    {L"舱门打开。暖意只够覆盖一个月台。有人把一盆泥放在光里，说要种一棵梨树。你把退休证折成了花盆的托盘。",
     L"Warmth reaches just one platform. Someone sets a pot of soil in the light and promises pears. You fold "
     L"your retirement papers under it to catch the water."},
    {L"你的影子先下了车。你逐一掀开座套，直到确认阳光只需要照暖一把椅子。",
     L"Your shadow gets off first. You lift every seat cover before you accept it. The sun has just one chair "
     L"to warm."},
    {L"你把车头调向永夜。此后，沿线的人每隔七天就能在铁轨上摸到温度。",
     L"You turn back into the night. Every seven days the people along the line can feel warmth in the rails."},
    {L"门开了。冷票的主人钻进人群。次日全城恢复供暖，没人再能在玻璃上呵出一口白气。",
     L"The cold ticket slips into the crowd. Heating returns the next day. No one can fog a window with their "
     L"breath."},
    {L"你接通母钟。灰港又下起雪。今天是你退休的日子，桌上有一封电报。你忽然记得，信封是你亲手封的。",
     L"The clock starts. Snow falls at Ash Quay. Your last shift. A wire on the desk. This time you remember "
     L"sealing it yourself."},
    {L"你按下两张温热的票，剪断旁路。程音终于说完那一秒的最后一个字。各地迎来不同的清晨。你留在零号台，给第一班"
     L"普通列车放行。",
     L"Two warm tickets. You cut the bypass. Yin finishes her word at last. Morning reaches each town in its "
     L"own time. You stay at Zero to clear the first ordinary train."},
    {L"温鹭念到最后一个名字。苏芒答了声「到」。第十三秒，所有站钟都错开了一点。电报机走出一张空白纸。你等了很久"
     L"，直到阳光从背后照透它。",
     L"Wen reads the last name. Su answers, 'Here.' On the thirteenth second, every clock drifts apart. The "
     L"wire prints a blank page. You wait until sunlight shines through it from behind."},
    {L"你把终端的光接进沿线的求救电台。沙霁念出六个名字，罗絮把九号舱的票根剪成了六张车票。窗外，一座接一座的水"
     L"塔亮了起来。这趟车向西开。",
     L"You feed the light into every distress beacon. Sha reads six names. Luo cuts six tickets from the cabin "
     L"stub. Water towers light up one by one. This train heads west."},
    {L"祁远翻过那块空白站牌，石辛把它钉回站台。车门开了。第一个从正午走出来的人是程音。她看了看手表，问你怎么晚"
     L"了三分钟。",
     L"Qi turns the blank sign over. Shi nails it back to the platform. Yin is the first to step out of noon. "
     L"She checks her watch and asks why you are three minutes late."}};
static_assert(std::size(stops) == StationCount && std::size(endings) == EndingCount &&
              std::size(epilogues) == EndingCount);
} // namespace rail
