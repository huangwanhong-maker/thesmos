// Checks of continuity (decision 0018), on the example charter given an office assigned by a chair, a deputy and a residual decision:
// the part read and admitted with its faults; holdover, under which a position held is never left vacant by its term alone, on 100
// random chronicles (Proposition 53); acting holders, who have a vacant office's powers and no holding of it; the residual decision,
// which fills a position that is vacant, has no acting holder and cannot be entered by its ordinary rule, and nothing else; a caretaker
// appointed by the group a group was formed within, admitted only while nothing within the group can fill the office, its holding
// ended when another holds the position; silence on a route, past whose term the review body answers; the viability of a charter with
// its first holders; and the stalls of a state, each with its remedy, every vacant office of a viable charter with a staffed residual
// body filled by an act its parties may make, on 100 random states (Proposition 54).

#include <thesmos/chronicle/briefing.hpp>
#include <thesmos/chronicle/chronicle.hpp>
#include <thesmos/chronicle/profile.hpp>

#include <calx/random/stream.hpp>
#include <calx/verification/check.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace thesmos;
using acts::Act;
using chronicle::State;
using kernel::Kind;
using kernel::Parties;
namespace ch = thesmos::chronicle;
namespace js = symploke::jsonld;
using Json = symploke::jsonld::Json;
using Holders = std::vector<std::pair<std::string, std::string>>;

namespace {
std::string slurp(const std::string& path) {
  std::ifstream in(path);
  std::stringstream s;
  s << in.rdbuf();
  return s.str();
}
long long between(calx::random::Stream& r, long long lo, long long hi) { return lo + static_cast<long long>(r.below(static_cast<std::uint64_t>(hi - lo + 1))); }
bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }
Act act(std::string author, std::string kind, long long turn, std::map<std::string, std::string> fields = {}) {
  Act a;
  a.author = std::move(author), a.kind = std::move(kind), a.turn = turn, a.fields = std::move(fields);
  return a;
}
Json workshop() { return js::parse(slurp(std::string(THESMOS_DATA) + "/examples/workshop.json")); }
Json set_at(Json doc, const std::string& pointer, const std::string& value) {
  const js::Patched p = js::patch(doc, js::parse(R"([{"op": "add", "path": ")" + pointer + R"(", "value": )" + value + "}]"));
  return p.ok ? p.value : doc;
}
// The example charter with a chair that assigns the steward, a deputy that acts while the steward's office is vacant, a term of three
// turns for the steward (held over, or not), and a residual decision of the assembly (taken by any one member, or by a majority).
Json hall(bool holdover, bool deputy_acts = true, const std::string& residual_rule = "any one") {
  Json doc = workshop();
  doc = set_at(set_at(doc, "/positions/deputy", R"({"held by": ["person"]})"), "/boundary/deputy", R"({"entry": {"decided by": "admit"}, "exit": "free"})");
  doc = set_at(set_at(doc, "/positions/chair", R"({"held by": ["person"]})"), "/boundary/chair", R"({"entry": {"decided by": "appoint steward"}, "exit": "free"})");
  std::string steward = R"({"entry": {"assigned by": "chair"}, "exit": "free", "term": 3)";
  if (holdover) steward += R"(, "on expiry": "holdover")";
  if (deputy_acts) steward += R"(, "if vacant": ["deputy"])";
  doc = set_at(doc, "/boundary/steward", steward + "}");
  doc = set_at(doc, "/choice/-", R"({"who": "chair", "may": ["admit"]})");
  if (!residual_rule.empty()) {
    doc = set_at(doc, "/aggregation/fill a vacancy", R"({"body": "assembly", "rule": ")" + residual_rule + R"(", "count by": "person", "tempo": "operative"})");
    doc.set("continuity", js::parse(R"({"residual": "fill a vacancy"})"));
  }
  return doc;
}
Parties parties() {
  Parties ps;
  for (const char* p : {"sam", "rae", "cy", "dee", "eve", "fay", "kim"}) ps.add({p, Kind::person});
  ps.add({"upstream hall", Kind::community});
  return ps;
}
State founded(const Json& doc, const Holders& holders) {
  State s(parties(), constitutions::read(doc));
  Act f = act(holders.front().first, "found", 0);
  f.holders = holders;
  ch::step(s, f);
  return s;
}
bool acting(const ch::Profile& p, const std::string& position, const std::string& party, const std::string& how) {
  for (const auto& a : p.acting)
    if (a.position == position && a.party == party && a.how == how) return true;
  return false;
}
// The stall of a matter among those found, or one with no matter where there is none.
ch::Stall stall(const std::vector<ch::Stall>& all, const std::string& matter, const std::string& id) {
  for (const auto& x : all)
    if (x.matter == matter && x.id == id) return x;
  return {};
}
}  // namespace

int main() {
  calx::verification::Suite s;

  // ---- 1. The part read and admitted ----
  {
    const auto c = constitutions::read(hall(true));
    const auto faults = constitutions::admission(c);
    Json bad = hall(true);
    bad = set_at(bad, "/boundary/reviewer", R"({"entry": {"decided by": "admit"}, "exit": "free", "on expiry": "holdover", "if vacant": ["ghost", "reviewer"]})");
    bad = set_at(bad, "/boundary/member", R"({"entry": {"decided by": "admit"}, "exit": "free", "on expiry": "rotation"})");
    bad.set("continuity", js::parse(R"({"residual": "acclaim", "heir": "sam"})"));
    std::size_t named = 0;
    for (const auto& f : constitutions::admission(constitutions::read(bad)))
      for (const char* part : {"holds over past a term, and declares none", "names the position ghost", "names itself to act", "left to \"holdover\" or to \"vacancy\"", "acclaim, which has no rule",
                               "no clause \"heir\""})
        named += f.condition == 1 && has(f.reason, part);
    s.require("a charter declares holdover on a position with a term, the positions that act while one is vacant, and a residual decision; a holdover with no term, an acting "
              "position that is none or the position itself, an expiry that is no way the ground knows and a residual decision with no rule are faults of closure",
              faults.empty() && c.boundary.at("steward").holdover && c.boundary.at("steward").if_vacant == std::vector<std::string>{"deputy"} && c.continuity.residual == "fill a vacancy" &&
                  named == 6 && constitutions::level_of_part(c, "continuity") == "constitutional",
              (faults.empty() ? std::string() : faults.front().reason) + " named " + std::to_string(named));
  }

  // ---- 2. Holdover ----
  {
    State held = founded(hall(true, false), {{"sam", "steward"}, {"rae", "reviewer"}, {"kim", "chair"}});
    State bare = founded(hall(false, false), {{"sam", "steward"}, {"rae", "reviewer"}, {"kim", "chair"}});
    for (State* st : {&held, &bare}) ch::step(*st, act("rae", "say", 5));
    const bool over = held.owns("sam", "steward") && !bare.owns("sam", "steward") && acting(ch::profile(held, "rae"), "steward", "sam", "held over") && ch::profile(held).acting.empty() && bare.vacant("steward");
    const auto assigned = ch::step(held, act("kim", "admit", 6, {{"position", "steward"}, {"whom", "cy"}}));
    ch::step(held, act("rae", "say", 6));
    s.require("under holdover a steward past its term stays while no steward within term holds the office, and is shown as held over; without it the office falls vacant; "
              "once a steward within term enters, the one past its term holds no more. Who holds over is shown to those who may see the holders",
              over && assigned.admitted && held.owns("cy", "steward") && !held.owns("sam", "steward") && ch::profile(held, "rae").acting.empty(), assigned.reason);
    // Proposition 53: under holdover a position that was held is vacant only after a leaving.
    calx::random::Stream r(20261202, 53, 0, 0);
    const std::vector<std::string> people = {"sam", "rae", "cy", "dee", "eve"};
    std::size_t runs = 100, never_vacant = 0, vacated = 0;
    for (std::size_t run = 0; run < runs; run++) {
      State st = founded(hall(true, false), {{"sam", "steward"}, {"rae", "reviewer"}, {"kim", "chair"}});
      State plain = founded(hall(false, false), {{"sam", "steward"}, {"rae", "reviewer"}, {"kim", "chair"}});
      bool vacant_ever = false, plain_vacant = false;
      for (int k = 1; k <= 30; k++) {
        const std::string whom = people[between(r, 0, 4)];
        const Act a = between(r, 0, 2) == 0 ? act("kim", "admit", k, {{"position", "steward"}, {"whom", whom}}) : act(whom, "say", k);
        ch::step(st, a), ch::step(plain, a);
        vacant_ever = vacant_ever || st.vacant("steward");
        plain_vacant = plain_vacant || plain.vacant("steward");
      }
      never_vacant += !vacant_ever, vacated += plain_vacant;
    }
    s.require("on 100 random chronicles of assignments and other acts, a steward's office under holdover is never vacant, while without holdover the same acts leave it vacant "
              "in most (Proposition 53)",
              never_vacant == runs && vacated > 50, std::to_string(never_vacant) + " never vacant; " + std::to_string(vacated) + " vacated without holdover");
  }

  // ---- 3. Acting holders ----
  {
    State st = founded(hall(false), {{"sam", "steward"}, {"dee", "deputy"}, {"rae", "reviewer"}, {"kim", "chair"}});
    const auto early = ch::step(st, act("dee", "admit", 2, {{"position", "reviewer"}, {"whom", "cy"}}));
    ch::step(st, act("rae", "say", 5));
    const bool acts = st.vacant("steward") && st.holds("dee", "steward") && !st.owns("dee", "steward") && st.filled("steward") && st.member("dee", "stewards");
    const auto as_steward = ch::step(st, act("dee", "admit", 5, {{"position", "reviewer"}, {"whom", "cy"}}));
    const auto leaves = ch::step(st, act("dee", "leave", 5, {{"position", "steward"}}));
    const auto b = ch::brief(st, "dee", {}, {}, 5);
    const bool shown = b.acting == std::vector<std::string>{"steward"} && std::find(b.positions.begin(), b.positions.end(), "steward") != b.positions.end() &&
                       acting(ch::profile(st, "dee"), "steward", "dee", "acting") && ch::stalls(st, 5).empty();
    ch::step(st, act("kim", "admit", 6, {{"position", "steward"}, {"whom", "sam"}}));
    const auto after = ch::step(st, act("dee", "admit", 6, {{"position", "reviewer"}, {"whom", "eve"}}));
    s.require("while the steward's office is vacant its deputy acts in it: it has the office's powers and its seat in the office's body, and admits a reviewer; it holds no "
              "position there to leave; the briefing and the profile show it as acting; once a steward enters, the deputy's powers of that office end",
              !early.admitted && acts && as_steward.admitted && st.owns("cy", "reviewer") && !leaves.admitted && has(leaves.reason, "not held") && shown && !after.admitted,
              early.reason + " | " + as_steward.reason + " | " + leaves.reason + " | " + after.reason);
  }

  // ---- 4. The residual decision ----
  {
    State st = founded(hall(false), {{"sam", "steward"}, {"rae", "reviewer"}});
    const auto while_held = ch::step(st, act("rae", "admit", 2, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}}));
    ch::step(st, act("rae", "say", 5));
    const auto open_entry = ch::step(st, act("rae", "admit", 5, {{"position", "contributor"}, {"whom", "cy"}, {"residual", "yes"}}));
    const auto outsider = ch::step(st, act("fay", "admit", 5, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}}));
    const auto unfit = ch::step(st, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "upstream hall"}, {"residual", "yes"}}));
    const auto waits = ch::stalls(st, 5);
    const ch::Stall office = stall(waits, "office", "steward");
    const std::string asked = [&] {
      for (const auto& w : ch::brief(st, "rae", {}, {}, 5).work)
        if (w.kind == "fill" && w.id == "steward") return w.what;
      return std::string();
    }();
    const auto filled = ch::step(st, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}}));
    s.require("the residual decision fills a position that is vacant, has no acting holder and cannot be entered by its ordinary rule: here the steward's office, assigned by a "
              "chair that no one holds. It fills no position that is held or that its ordinary rule can fill, at no outsider's hand and with no party that may not hold it; the "
              "stall and its remedy are shown, the briefing tells a member of the residual body, and the vacant chair stays listed with its ordinary rule as its remedy",
              !while_held.admitted && has(while_held.reason, "is held") && !open_entry.admitted && has(open_entry.reason, "ordinary rule") && !outsider.admitted &&
                  has(outsider.reason, "the body assembly") && !unfit.admitted && !office.matter.empty() && has(office.remedy, "the residual decision fill a vacancy") && has(asked, "is vacant") &&
                  filled.admitted && st.owns("cy", "steward") && stall(ch::stalls(st, 5), "office", "steward").matter.empty() &&
                  has(stall(ch::stalls(st, 5), "office", "chair").remedy, "ordinary rule"),
              while_held.reason + " | " + open_entry.reason + " | " + outsider.reason + " | " + office.remedy + " | " + filled.reason);
    // With a deputy in place the office has an acting holder, and the residual decision is not needed.
    State with_deputy = founded(hall(false), {{"sam", "steward"}, {"dee", "deputy"}, {"rae", "reviewer"}});
    ch::step(with_deputy, act("rae", "say", 5));
    const auto not_needed = ch::step(with_deputy, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}}));
    // Under a majority the residual decision needs a proposal that names the vacancy and the party.
    State by_vote = founded(hall(false, true, "majority"), {{"sam", "steward"}, {"rae", "reviewer"}});
    ch::step(by_vote, act("cy", "join", 1, {{"position", "contributor"}}));
    ch::step(by_vote, act("rae", "say", 5));
    const auto bare = ch::step(by_vote, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}}));
    ch::step(by_vote, act("rae", "propose", 5, {{"id", "fill-1"}, {"decision", "fill a vacancy"}, {"change.fill", "steward"}, {"change.whom", "dee"}}));
    for (const char* voter : {"rae", "cy"}) ch::step(by_vote, act(voter, "vote", 5, {{"id", "fill-1"}, {"value", "yes"}}));
    const auto another = ch::step(by_vote, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}, {"proposal", "fill-1"}}));
    const auto voted = ch::step(by_vote, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "dee"}, {"residual", "yes"}, {"proposal", "fill-1"}}));
    State none = founded(hall(false, true, ""), {{"sam", "steward"}, {"rae", "reviewer"}});
    ch::step(none, act("rae", "say", 5));
    const auto undeclared = ch::step(none, act("rae", "admit", 5, {{"position", "steward"}, {"whom", "cy"}, {"residual", "yes"}}));
    s.require("an office with an acting holder is not filled by the residual decision; taken by a majority, the decision needs a passed proposal that names the vacancy and the "
              "party; a charter that declares no residual decision has none",
              !not_needed.admitted && has(not_needed.reason, "acting holder") && !bare.admitted && has(bare.reason, "needs a proposal") && !another.admitted && voted.admitted &&
                  by_vote.owns("dee", "steward") && by_vote.proposals.at("fill-1").status == "adopted" && !undeclared.admitted && has(undeclared.reason, "no residual decision"),
              not_needed.reason + " | " + bare.reason + " | " + another.reason + " | " + voted.reason + " | " + undeclared.reason);
  }

  // ---- 5. A caretaker appointed upstream ----
  {
    // A group formed within "upstream hall", its steward entered by the stewards' own decision: when the only steward's term has run,
    // no one within can fill the office.
    Json doc = set_at(hall(false, false, ""), "/boundary/steward", R"({"entry": {"decided by": "admit"}, "exit": "free", "term": 3})");
    doc.set("name", Json::string("orphan group"));
    State st(parties(), constitutions::read(doc));
    ch::Certificate cert;
    cert.group = "orphan group", cert.within = "upstream hall", cert.item = "f-1", cert.kind = "working group", cert.charter = ch::charter_digest(st.rules);
    cert.place = 3, cert.size = 4, cert.seal = "a seal", cert.root = std::string(64, 'b'), cert.holders = {{"sam", "steward"}}, cert.lineage = {"upstream hall"};
    Act f = act("upstream hall", "found", 0, {{"community", "orphan group"}, {"formed within", "upstream hall"}, {"certificate", ch::written(cert)}});
    f.holders = cert.holders;
    const auto birth = ch::step(st, f);
    const auto too_soon = ch::step(st, act("upstream hall", "admit", 2, {{"position", "steward"}, {"whom", "fay"}, {"caretaker", "yes"}, {"appointment", "seal of the upstream report"}}));
    ch::step(st, act("fay", "say", 5));
    const ch::Stall office = stall(ch::stalls(st, 5), "office", "steward");
    const auto by_other = ch::step(st, act("kim", "admit", 5, {{"position", "steward"}, {"whom", "fay"}, {"caretaker", "yes"}, {"appointment", "x"}}));
    const auto unnamed = ch::step(st, act("upstream hall", "admit", 5, {{"position", "steward"}, {"whom", "fay"}, {"caretaker", "yes"}}));
    const auto appointed = ch::step(st, act("upstream hall", "admit", 5, {{"position", "steward"}, {"whom", "fay"}, {"caretaker", "yes"}, {"appointment", "seal of the upstream report"}}));
    const bool caring = appointed.admitted && st.owns("fay", "steward") && st.caretakers.count({"fay", "steward"}) && acting(ch::profile(st, "fay"), "steward", "fay", "caretaker");
    const auto restores = ch::step(st, act("fay", "admit", 5, {{"position", "steward"}, {"whom", "cy"}}));
    const bool ended = restores.admitted && st.owns("cy", "steward") && !st.owns("fay", "steward") && st.caretakers.empty();
    State rootless = founded(set_at(hall(false, false, ""), "/boundary/steward", R"({"entry": {"decided by": "admit"}, "exit": "free", "term": 3})"), {{"sam", "steward"}});
    ch::step(rootless, act("fay", "say", 5));
    const auto no_upstream = ch::step(rootless, act("upstream hall", "admit", 5, {{"position", "steward"}, {"whom", "fay"}, {"caretaker", "yes"}, {"appointment", "x"}}));
    const ch::Stall dead = stall(ch::stalls(rootless, 5), "office", "steward");
    s.require("where nothing within a group can fill an office, the group it was formed within appoints a caretaker: admitted only then, only from that group, and naming the "
              "upstream act; the caretaker holds the office and is shown so, and its holding ends when it has admitted a steward. A group formed within none has no such "
              "remedy, and its stall says so",
              birth.admitted && !too_soon.admitted && has(too_soon.reason, "is held") && !office.matter.empty() && has(office.remedy, "upstream hall, appoints a caretaker") && !by_other.admitted &&
                  has(by_other.reason, "appointed by upstream hall") && !unnamed.admitted && caring && ended && !no_upstream.admitted && has(no_upstream.reason, "formed within none") &&
                  !dead.matter.empty() && has(dead.remedy, "the group is stalled"),
              birth.reason + " | " + too_soon.reason + " | " + by_other.reason + " | " + unnamed.reason + " | " + appointed.reason + " | " + restores.reason + " | " + no_upstream.reason);
    // Upstream, the registrar enters the appointment in its register.
    Json up = workshop();
    up.set("formation", js::parse(R"({"registrar": "steward", "kinds": {"working group": {"by": "rule"}}})"));
    State upstream = founded(up, {{"sam", "steward"}, {"rae", "reviewer"}});
    Json child = workshop();
    child.set("name", Json::string("child group")), child.set("order", Json::string("working group"));
    Act petition = act("rae", "request", 1, {{"type", "formation"}, {"id", "f-1"}, {"kind", "working group"}, {"name", "child group"}, {"charter", js::dump(child)}});
    petition.holders = {{"rae", "steward"}};
    ch::step(upstream, petition);
    const auto not_registrar = ch::step(upstream, act("rae", "report", 2, {{"formed", "child group"}, {"caretaker", "fay"}, {"position", "steward"}}));
    const auto bare = ch::step(upstream, act("sam", "report", 2, {{"formed", "child group"}, {"caretaker", "fay"}}));
    const auto entered = ch::step(upstream, act("sam", "report", 2, {{"formed", "child group"}, {"caretaker", "fay"}, {"position", "steward"}}));
    s.require("the registrar of the upstream group, and no one else, enters the appointment of a caretaker to a position of a group formed within it",
              upstream.formed.count("child group") && !not_registrar.admitted && !bare.admitted && entered.admitted &&
                  upstream.formed.at("child group").appointments == std::vector<std::string>{"steward=fay@2"},
              not_registrar.reason + " | " + bare.reason + " | " + entered.reason);
  }

  // ---- 6. Silence on a route ----
  {
    Json doc = workshop();
    doc.set("routes", js::parse(R"({"applications": {"term": 2}, "questions": {"body": "stewards", "term": 2, "review": "assembly", "silence": "review"}, "petitions": {}})"));
    Json wrong = doc;
    wrong.get("routes")->set("questions", js::parse(R"({"body": "stewards", "silence": "review"})"));
    bool fault = false;
    for (const auto& f : constitutions::admission(constitutions::read(wrong))) fault = fault || has(f.reason, "silence");
    State st = founded(doc, {{"sam", "steward"}, {"rae", "reviewer"}});
    ch::step(st, act("cy", "join", 1, {{"position", "contributor"}}));
    const auto asked = ch::step(st, act("cy", "request", 1, {{"type", "question"}, {"id", "q-1"}, {"about", "rule"}, {"subject", "who checks a source"}}));
    const auto early = ch::step(st, act("rae", "answer", 3, {{"id", "q-1"}, {"outcome", "ruled"}, {"reading", "another origin checks it"}}));
    const auto late = ch::step(st, act("rae", "answer", 4, {{"id", "q-1"}, {"outcome", "ruled"}, {"reading", "another origin checks it"}}));
    s.require("a route may send silence to review: a question unanswered past its term is answered by a member of the review body, and not before; a route that names no term "
              "or no review body may not declare it",
              constitutions::admission(constitutions::read(doc)).empty() && fault && asked.admitted && !early.admitted && has(early.reason, "not on the route") && late.admitted &&
                  st.items.at("q-1").status == "ruled" && st.rulings.count("q-1"),
              asked.reason + " | " + early.reason + " | " + late.reason);
  }

  // ---- 7. Viability ----
  {
    const auto plain = constitutions::viability(constitutions::read(workshop()), {{"sam", "steward"}});
    const auto chaired = constitutions::viability(constitutions::read(hall(false)), {{"sam", "steward"}});
    Json broken = hall(false, false, "");
    broken.get("boundary")->get("chair")->erase("entry");
    const auto stuck = constitutions::viability(constitutions::read(broken), {{"sam", "steward"}});
    const auto first_only = constitutions::viability(constitutions::read(broken), {{"sam", "steward"}, {"kim", "chair"}});
    const auto empty = constitutions::viability(constitutions::read(set_at(workshop(), "/boundary/contributor", R"({"entry": {"decided by": "admit"}, "exit": "free"})")), {});
    Json mended = broken;
    mended = set_at(mended, "/aggregation/fill a vacancy", R"({"body": "assembly", "rule": "any one", "count by": "person", "tempo": "operative"})");
    mended.set("continuity", js::parse(R"({"residual": "fill a vacancy"})"));
    const auto with_residual = constitutions::viability(constitutions::read(mended), {{"sam", "steward"}});
    auto says = [](const constitutions::Viability& v, const std::string& part) {
      for (const auto& f : v.findings)
        if (has(f, part)) return true;
      return false;
    };
    s.require("a charter with its first holders is viable when every position can come to be held and every body can have a member, from the first holders and from what "
              "anyone outside may do; a position with no rule of entry that no first holder holds can never be held, one that only its first holders hold can never be filled "
              "again, and a charter with no open entry and no first holder can staff nothing; a residual decision restores viability",
              plain.viable() && chaired.viable() && !stuck.viable() && says(stuck, "the position chair can never come to be held") && !first_only.viable() &&
                  says(first_only, "the position chair is held by its first holders alone") && !empty.viable() && says(empty, "the body stewards can never have a member") &&
                  with_residual.viable(),
              (stuck.findings.empty() ? std::string() : stuck.findings.front()) + " | " + (first_only.findings.empty() ? std::string() : first_only.findings.front()) + " | " +
                  (with_residual.findings.empty() ? std::string() : with_residual.findings.front()));
    // A petition to form a group with a charter that is not viable is found so by its examination.
    Json up = workshop();
    up.set("formation", js::parse(R"({"registrar": "steward", "kinds": {"working group": {"by": "rule"}}})"));
    State upstream = founded(up, {{"sam", "steward"}, {"rae", "reviewer"}});
    Json draft = broken;
    draft.set("name", Json::string("stuck group")), draft.set("order", Json::string("working group"));
    const auto ex = ch::examine_draft(upstream, "working group", "stuck group", js::dump(draft), {{"rae", "steward"}}, "rae");
    bool found = false;
    for (const auto& f : ex.findings) found = found || has(f, "not viable");
    s.require("the examination of a petition finds a draft charter that is not viable", found, ex.findings.empty() ? "" : ex.findings.front());
  }

  // ---- 8. Stalls ----
  {
    State healthy = founded(hall(true), {{"sam", "steward"}, {"rae", "reviewer"}, {"kim", "chair"}});
    // An item only its own party could answer: a question to the stewards asked by the only steward.
    Json doc = workshop();
    doc.set("routes", js::parse(R"({"applications": {"term": 2}, "questions": {"body": "stewards", "term": 2, "review": "assembly", "silence": "review"}, "petitions": {}})"));
    State st = founded(doc, {{"sam", "steward"}, {"rae", "reviewer"}});
    ch::step(st, act("sam", "request", 1, {{"type", "question"}, {"id", "q-1"}, {"about", "rule"}, {"subject", "a point"}}));
    const ch::Stall item = stall(ch::stalls(st, 1), "item", "q-1");
    // A body with no member: every steward gone, in a charter with no residual decision.
    State empty = founded(set_at(hall(false, false, ""), "/boundary/steward", R"({"entry": {"decided by": "admit"}, "exit": "free", "term": 3})"), {{"sam", "steward"}, {"rae", "reviewer"}});
    ch::step(empty, act("rae", "say", 5));
    const auto waits = ch::stalls(empty, 5);
    const ch::Stall body = stall(waits, "body", "stewards");
    const auto shown = ch::profile(empty);
    s.require("a state with every office filled and every body staffed has no stall; a question that only its own party could answer is one, its remedy the review body past "
              "the term; a body with no member is one, and the profile shows the stalls to every reader",
              ch::stalls(healthy, 0).empty() && !item.matter.empty() && has(item.remedy, "the review body assembly") && !body.matter.empty() && has(body.waits, "has no member") && !stall(waits, "office", "steward").matter.empty() &&
                  shown.stalls.size() == waits.size(),
              item.remedy + " | " + body.waits);
    // Proposition 54: in a viable charter whose residual body has a member, every vacant office is filled by an act its parties may make.
    calx::random::Stream r(20261202, 54, 0, 0);
    const std::vector<std::string> people = {"sam", "rae", "cy", "dee", "eve", "fay", "kim"};
    std::size_t states = 0, stalled = 0, restored = 0;
    std::string first;
    for (int run = 0; run < 100; run++) {
      Holders holders = {{"sam", "steward"}};
      for (const char* position : {"reviewer", "chair", "deputy", "contributor", "member"})
        if (between(r, 0, 1)) holders.push_back({people[between(r, 1, 6)], position});
      State x = founded(hall(false, between(r, 0, 1) == 1), holders);
      const long long turn = 5;
      for (const auto& [party, position] : holders)
        if (position != "steward" && between(r, 0, 2) == 0) ch::step(x, act(party, "leave", turn, {{"position", position}}));
      ch::step(x, act("sam", "say", turn));  // the steward's term has run
      if (!ch::detail::body_has_member(x, "assembly")) continue;
      states++;
      bool any = false, all = true;
      for (int round = 0; round < 6; round++) {
        const auto waits_now = ch::stalls(x, turn);
        if (waits_now.empty()) break;
        any = true;
        for (const auto& w : waits_now) {
          if (w.matter != "office") continue;
          std::string member;
          for (const auto& [key, since] : x.positions)
            if (x.member(key.first, "assembly")) member = key.first;
          const auto o = ch::enterable(x, w.id) ? ch::step(x, act("kim", "say", turn)) : ch::step(x, act(member, "admit", turn, {{"position", w.id}, {"whom", "eve"}, {"residual", "yes"}}));
          if (!o.admitted && first.empty()) first = w.id + ": " + o.reason;
        }
      }
      for (const auto& w : ch::stalls(x, turn)) all = all && (w.matter != "office" || ch::enterable(x, w.id));
      stalled += any, restored += any && all;
      if (any && !all && first.empty()) first = "run " + std::to_string(run) + " keeps a vacant office that no rule can fill";
    }
    s.require("on 100 random states of a viable charter whose residual body has a member, every vacant office that its ordinary rule cannot fill is filled by an admission under "
              "the residual decision, made by a member of that body (Proposition 54)",
              states > 60 && stalled > 20 && restored == stalled && first.empty(), std::to_string(restored) + " of " + std::to_string(stalled) + " stalled states restored, of " + std::to_string(states) +
                                                                                    (first.empty() ? "" : "; " + first));
  }
  return s.done();
}
