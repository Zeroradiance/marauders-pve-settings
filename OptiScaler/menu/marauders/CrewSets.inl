// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
//
// The Crew tab and the Saved sets box. Part of MaraudersMenu.cpp.

// SAVED SETS -----------------------------
static void DrawSets(Canvas& canvas)
{
    const auto sets = store.Sets();
    const auto name = Store::SetName(menu.setName);
    const bool there = std::find(sets.begin(), sets.end(), name) != sets.end();
    {
        const auto at = Row_(canvas, { "mine-name", "Name", "Letters, numbers, spaces, - and _" }, u(42));
        const float bw = u(230);
        {
            Framed framed(42.0f);
            ImGui::SetCursorScreenPos(at.at);
            ImGui::SetNextItemWidth(at.width - bw - u(8));
            ImGui::InputTextWithHint("##setname", "What to call this set", menu.setName, sizeof(menu.setName));
        }
        if (Ui::Button("save", { at.at.x + at.width - bw, at.at.y }, { bw, u(42) },
                       there ? "Save over it" : "Save as it is now", 18, name.empty() || !store.Found()) &&
            store.SaveSet(name))
            menu.setNote = "Saved " + name;
    }
    if (!menu.setNote.empty())
        Paragraph(canvas, menu.setNote.c_str(), C().patina, 16);
    if (sets.empty())
        Paragraph(canvas, "No saved sets yet", C().dim, 16);
    for (const auto& set : sets)
    {
        ImGui::PushID(set.c_str());
        const auto at = Row_(canvas, { "mine-load", set.c_str(), "" }, u(42));
        const float bw = u(150);
        if (Ui::Button("load", { at.at.x + at.width - bw * 2.0f - u(8), at.at.y }, { bw, u(42) }, "Load", 18) &&
            store.LoadSet(set))
            menu.setNote = "Loaded " + set + ". Most of it counts from the next game start";
        if (Ui::Button("delete", { at.at.x + at.width - bw, at.at.y }, { bw, u(42) }, "Delete", 18))
        {
            menu.askedName = set;
            menu.popup = Popup::DeleteSet;
        }
        ImGui::PopID();
    }
}

// CREW -----------------------------
struct Mate
{
    std::string id;
    std::string name;
    int level = 1;
    int wage = 0;
    int fee = 0;
    bool bring = true;
    bool gunner = false;
};

// What the stand-in last heard from the server (bridge/crew.json)
struct CrewList
{
    bool heard = false;
    long long cash = 0;
    std::vector<Mate> crew;
    std::vector<Mate> pool;
    std::string unpaid;
};

static constexpr size_t kSeats = 3; // As the server has it
static constexpr double kAnswerWithin = 5000.0;

static std::vector<Mate> Mates(const nlohmann::json& list)
{
    std::vector<Mate> mates;
    if (!list.is_array())
        return mates;
    for (const auto& one : list)
    {
        if (!one.is_object())
            continue;
        const auto number = [&one](const char* key, int usual)
        {
            const auto at = one.find(key);
            return at != one.end() && at->is_number() ? at->get<int>() : usual;
        };
        const auto flag = [&one](const char* key, bool usual)
        {
            const auto at = one.find(key);
            return at != one.end() && at->is_boolean() ? at->get<bool>() : usual;
        };
        const auto name = one.find("name");
        const int id = number("id", -1);
        if (name == one.end() || !name->is_string() || id < 0)
            continue;
        mates.push_back({ std::to_string(id), name->get<std::string>(), number("level", 1), number("wage", 0),
                          number("fee", 0), flag("bring", true), flag("gunner", false) });
    }
    return mates;
}

static const CrewList& Crew()
{
    static std::string from;
    static CrewList list;
    const auto text = store.Content("bridge/crew.json");
    if (text == from)
        return list;
    from = text;
    list = {};
    const auto json = nlohmann::json::parse(text, nullptr, false);
    if (!json.is_object() || !json.contains("crew") || !json.contains("pool"))
        return list;
    list.heard = true;
    if (const auto cash = json.find("cash"); cash != json.end() && cash->is_number())
        list.cash = cash->get<long long>();
    list.crew = Mates(json["crew"]);
    list.pool = Mates(json["pool"]);
    if (const auto unpaid = json.find("unpaid"); unpaid != json.end() && unpaid->is_array())
        for (const auto& name : *unpaid)
            if (name.is_string())
                list.unpaid += (list.unpaid.empty() ? "" : ", ") + name.get<std::string>();
    return list;
}

static void CrewOrder(const std::string& order)
{
    menu.crewSilent = false;
    if (store.Order(order))
    {
        menu.askedAt = host->nowMs;
        menu.asking = true;
    }
}

// True while an order has not been taken. One nobody takes is taken back, so it is not given by surprise later.
static bool CrewWaiting()
{
    if (!store.Exists("bridge/crew_ask"))
        return false;
    if (menu.askedAt <= 0.0)
        menu.askedAt = host->nowMs;
    if (host->nowMs - menu.askedAt < kAnswerWithin)
        return true;
    store.Remove("bridge/crew_ask");
    menu.crewSilent = true;
    return false;
}

static void DrawCrew(Canvas& canvas)
{
    const bool waiting = CrewWaiting();
    const CrewList& list = Crew();
    const bool off = waiting || !store.Found();
    // Nothing heard yet: ask, and again now and then
    if (!list.heard && !off && host->nowMs - menu.askedAt > kAnswerWithin * 2.0)
        CrewOrder("list");

    canvas.y += u(12);
    char text[160];
    if (list.heard)
        snprintf(text, sizeof(text), "You have $%lld. Up to %zu can be hired", list.cash, kSeats);
    else
        snprintf(text, sizeof(text), "Nothing heard from the server yet");
    Row_(canvas, { "crew-list", "Your crew", text }, u(20));
    if (menu.crewSilent)
        Paragraph(canvas, "No answer. Start the game from our launcher, with the server running", C().flare, 16);
    else if (menu.asking && !waiting)
    {
        const auto said = store.Content("bridge/crew_said");
        if (!said.empty())
            Paragraph(canvas, said.c_str(), C().patina, 16);
    }
    if (!list.unpaid.empty())
    {
        const auto unpaid = "Not enough for their wage, would stay home: " + list.unpaid;
        Paragraph(canvas, unpaid.c_str(), C().flare, 16);
    }
    if (list.heard && list.crew.empty())
        Paragraph(canvas, "Nobody hired", C().dim, 16);

    for (const auto& mate : list.crew)
    {
        ImGui::PushID(mate.id.c_str());
        snprintf(text, sizeof(text), "Level %d, $%d a raid", mate.level, mate.wage);
        const auto at = Row_(canvas, { "mate", mate.name.c_str(), text }, u(42));
        static const char* where[] = { "Comes along", "Stays home" };
        const int pressed = Ui::Segments("bring", at.at, u(300), u(42), where, 2, mate.bring ? 0 : 1, 0, 18, off);
        if (pressed >= 0 && pressed != (mate.bring ? 0 : 1))
            CrewOrder((pressed == 0 ? "come " : "home ") + mate.id);
        if (Ui::Button("guns", { at.at.x + u(308), at.at.y }, { u(154), u(42) },
                       mate.gunner ? "On the guns" : "Give the guns", 18, off || mate.gunner))
            CrewOrder("gunner " + mate.id);
        if (Ui::Button("go", { at.at.x + u(470), at.at.y }, { at.width - u(470), u(42) }, "Let go", 18, off))
        {
            menu.askedName = mate.name;
            menu.askedId = mate.id;
            menu.popup = Popup::Dismiss;
        }
        ImGui::PopID();
    }

    canvas.y += u(12);
    Row_(canvas, { "hire", "Looking for work", "Some move on after each raid" }, u(20));
    const bool full = list.crew.size() >= kSeats;
    for (const auto& mate : list.pool)
    {
        ImGui::PushID(mate.id.c_str());
        snprintf(text, sizeof(text), "Level %d, $%d to hire, then $%d a raid", mate.level, mate.fee, mate.wage);
        const auto at = Row_(canvas, { "pool", mate.name.c_str(), text }, u(42));
        const bool poor = list.cash < mate.fee;
        const char* label = full ? "Crew is full" : poor ? "Not enough money" : "Hire";
        const float bw = u(230);
        if (Ui::Button("hire", { at.at.x + at.width - bw, at.at.y }, { bw, u(42) }, label, 18, off || full || poor))
            CrewOrder("hire " + mate.id);
        ImGui::PopID();
    }

    canvas.y += u(12);
    Paragraph(canvas, "Orders", C().bone, 19, Weight::SemiBold);
    canvas.y += u(6);
    Row_(canvas,
         { "crew-orders", "In a raid, on foot",
           "H: they hold where they are, or follow you again. G: they go where you aim. "
           "These two are keys only, not in this menu" },
         u(20));
    SliderRow(canvas, "Your crew:FOLLOW_NEAR", "How close they stay to you", "", nullptr);
    SliderRow(canvas, "Your crew:BASE_HP", "Their health", "At level 1. Enemies have 100", nullptr);
}
