#pragma once
#include <ui/ProgramBrowser.h>
namespace catalogue {
inline String code(int id){
    return String::charToString('A'+id%64/8)+"0"+String(id%8+1);
}
inline StringArray tags(int id){
    static constexpr const char* groups[][8]={
        {"Keys","Strings Pad","Winds","Choir Pad","Bells","Bass","Vector Pad","FX"},
        {"Keys","Bass","Stabs","Lead","Pad","Pluck","Rave","Drums"},
        {"Choir","Choir Pad","Choir Pad","Choir Pad","Choir Vector Pad","Choir Pad","Choir Pad","Choir Pad"},
        {"Keys","Bells","Pad","Pad","Brass","Pluck","Motion Pad","Pad"},
        {"Pluck","Winds","Pluck","Strings Pad","Keys","Pluck","Winds","Pluck"},
        {"Keys","Strings Pad","FX","FX","Keys","FX Pad","FX","FX Pad"}
    };
    static_assert(std::size(groups)==std::size(mk::cards));
    return StringArray::fromTokens(groups[id/64][id%64/8],false);
}
inline File star(int id){
    return File::getSpecialLocation(File::userApplicationDataDirectory)
        .getChildFile("Attic Workshop/Muistikuva/Favourites")
        .getChildFile(String(mk::cards[id/64].label).upToFirstOccurrenceOf(" ",false,false)+"-"+code(id)+".fav");
}
inline std::vector<kh::ui::ProgramEntry> programs(){
    std::vector<kh::ui::ProgramEntry> items;
    for(int id=0;id<mk::programCount;++id){
        auto& c=mk::cards[id/64];
        items.push_back({id,String::fromUTF8(mk::programName(id)),c.label,code(id),
                         String::fromUTF8(c.groups[id%64/8]),tags(id),star(id).existsAsFile()});
    }
    return items;
}
}
