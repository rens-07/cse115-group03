#include <stdlib.h>
#include "word.h"
#include "game.h"

WORDS selected_entry;

static const WORDS words[] = {
    {"Alarm", "Alert sound"},
    {"Angel", "Winged messenger"},
    {"Arena", "Sports stadium"},
    {"Arrow", "Bow projectile"},
    {"Badge", "Emblem pin"},
    {"Beach", "Sandy shore"},
    {"Beast", "Large wild creature"},
    {"Bench", "Long seat"},
    {"Blade", "Knife edge"},
    {"Blaze", "Bright fire"},
    {"Bloom", "Flower opening"},
    {"Board", "Flat plank"},
    {"Bonus", "Extra reward"},
    {"Brain", "Thinking organ"},
    {"Brake", "Stopping device"},
    {"Brick", "Building block"},
    {"Brook", "Small stream"},
    {"Brush", "Bristle tool"},
    {"Cabin", "Small wooden house"},
    {"Cable", "Thick wire"},
    {"Camel", "Humped desert animal"},
    {"Cargo", "Shipped goods"},
    {"Cedar", "Aromatic evergreen tree"},
    {"Chain", "Linked metal rings"},
    {"Chalk", "Board writing stick"},
    {"Chest", "Ribcage or storage box"},
    {"Chime", "Bell sound"},
    {"Claw", "Sharp animal nail"},
    {"Cliff", "Steep rock face"},
    {"Coach", "Team trainer"},
    {"Coast", "Land by the sea"},
    {"Coins", "Metal money"},
    {"Comet", "Icy space traveler"},
    {"Coral", "Sea reef structure"},
    {"Couch", "Living room sofa"},
    {"Craft", "Skilled handmade work"},
    {"Crane", "Tall lifting machine"},
    {"Creek", "Narrow stream"},
    {"Crown", "Royal headdress"},
    {"Crust", "Outer layer or bread edge"},
    {"Dancer", "Rhythmic performer"},
    {"Dawn", "Early morning light"},
    {"Deer", "Forest herbivore"},
    {"Depth", "Distance downward"},
    {"Diary", "Daily journal"},
    {"Ditch", "Dug trench"},
    {"Diver", "Underwater swimmer"},
    {"Dock", "Boat loading pier"},
    {"Dove", "White peace bird"},
    {"Draft", "Rough version or air current"},
    {"Drain", "Water outlet"},
    {"Drum", "Percussion instrument"},
    {"Dust", "Fine dry particles"},
    {"Earth", "Third planet from the Sun"},
    {"Edge", "Outer border"},
    {"Entry", "Way in or listed item"},
    {"Event", "Planned occasion"},
    {"Farm", "Crop and livestock land"},
    {"Feast", "Large meal"},
    {"Fence", "Yard boundary"},
    {"Fern", "Leafy woodland plant"},
    {"Field", "Open land area"},
    {"Flame", "Visible part of fire"},
    {"Flash", "Sudden bright light"},
    {"Fleet", "Group of ships or vehicles"},
    {"Flesh", "Soft body tissue"},
    {"Flood", "Water overflow"},
    {"Floor", "Room surface walked on"},
    {"Flute", "Wind musical instrument"},
    {"Foam", "Bubble cluster"},
    {"Foil", "Thin metal sheet"},
    {"Fork", "Pronged eating tool"},
    {"Fort", "Defended stronghold"},
    {"Fossil", "Preserved ancient remains"},
    {"Frame", "Border around a picture"},
    {"Frog", "Jumping amphibian"},
    {"Fuel", "Material burned for power"},
    {"Fume", "Strong gas or smoke"},
    {"Furnace", "High-heat chamber"},
    {"Game", "Structured play or activity"},
    {"Gate", "Fence opening"},
    {"Gear", "Toothed wheel or equipment"},
    {"Ghost", "Spooky spirit"},
    {"Giant", "Enormous mythical being"},
    {"Globe", "Spherical world map"},
    {"Glove", "Hand covering"},
    {"Grain", "Harvested cereal seed"},
    {"Grape", "Small vine fruit"},
    {"Grass", "Green lawn plant"},
    {"Grill", "Metal cooking grate"},
    {"Guard", "Protector or watchman"}
};

void word_selector(void)
{
    size_t size = sizeof(words) / sizeof(WORDS);

    selected_entry = words[rand() % size];
    
    size_t i = 0;
    while (selected_entry.word[i] != '\0')
    {
        to_upper(&selected_entry.word[i++]);
    }
}