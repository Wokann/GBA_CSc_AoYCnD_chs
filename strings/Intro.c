#include "text.h"

// 旁白文本，是否在游戏流程中使用尚未确认。
const u8 *const Intro_000[] TEXT_PTR = (const u8 *const[]){
    LINE("野原一家居住的春日部"),
    LINE("最近新开了一家游乐园，"),
    NEXT_PAGE("叫作春日部电影乐园。"),
    LINE("在那里，人们可以通过虚拟现实影院机"),
    NEXT_PAGE("体验电影中的世界！"),
    LINE("小新首先"),
    NEXT_PAGE("要挑战的关卡，"),
    LINE("是【动感超人VS泳装魔王】的"),
    NEXT_PAGE("世界！！"),
    LINE("小新究竟能不能"),
    LINE("帮助动感超人呢？"),
    NULL
};
