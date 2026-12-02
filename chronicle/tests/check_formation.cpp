// Checks of the formation of groups within a group (decision 0017), on an invented society that forms working groups by rule, guilds
// by its registrar and leagues by a decision of its assembly: a petition with its draft charter and first holders, each founder's
// consent, the examination with its findings one by one, the decision by the record, by an office and by a body, no party to a
// petition deciding it; return and revision, review, silence past the term; the register, the limit and the reports of the registrar;
// the certificate and the birth of the new group from it; what a group is formed under binding its amendments and, where it descends,
// the groups formed within it; the end of a group at its term and by its own decision; and, on 60 random runs, every group in the
// register formed as its rule asks and every refused act changing nothing (Proposition 47).

#include <thesmos/behaviour/ontology.hpp>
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
using mandates::Mandate;
namespace ch = thesmos::chronicle;
namespace fm = thesmos::formation;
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
Act act(std::string author, std::string kind, long long turn, std::map<std::string, std::string> fields = {}, std::string mandate = {}) {
  Act a;
  a.author = std::move(author), a.kind = std::move(kind), a.turn = turn, a.fields = std::move(fields), a.mandate = std::move(mandate);
  return a;
}
Json workshop() { return js::parse(slurp(std::string(THESMOS_DATA) + "/examples/workshop.json")); }
Json set_at(Json doc, const std::string& pointer, const std::string& value) {
  const js::Patched p = js::patch(doc, js::parse(R"([{"op": "add", "path": ")" + pointer + R"(", "value": )" + value + "}]"));
  return p.ok ? p.value : doc;
}
// The society: the example charter with a decision that charters leagues and a part formation.
Json society() {
  Json doc = set_at(workshop(), "/aggregation/charter a league", R"({"body": "assembly", "rule": "majority", "count by": "person", "tempo": "operative"})");
  doc.set("formation", js::parse(R"({
    "registrar": "steward", "review": "assembly", "term": 2, "silence": "review",
    "kinds": {
      "working group": {"founders": {"who": "any position", "at least": 2}, "by": "rule", "requires": ["claims.outsiders is 'true'", "positions at most 6"],
                        "limit": 2, "term": 5, "binding": "descendants"},
      "guild": {"founders": ["reviewer", "steward", "member"], "by": "office", "requires": ["some bodies.*.of contains 'steward'"]},
      "league": {"founders": "anyone", "members": {"person": {"at least": 2}}, "by": {"decision": "charter a league"}, "requires": ["receiving.per-round at most 10"],
                 "binding": "formation"}
    }})"));
  return doc;
}
Parties parties() {
  Parties ps;
  for (const char* p : {"sam", "rae", "cy", "dee", "eve", "fay"}) ps.add({p, Kind::person});
  ps.add({"cy/bot", Kind::operative, "cy", "a provider"});
  return ps;
}
State founded(const Json& doc) {
  State s(parties(), constitutions::read(doc));
  Act f = act("sam", "found", 0);
  f.holders = {{"sam", "steward"}, {"rae", "reviewer"}};
  ch::step(s, f);
  for (const char* p : {"cy", "dee", "eve"}) ch::step(s, act(p, "join", 1, {{"position", "contributor"}}));
  return s;
}
// A draft charter: the example charter under another name, of a kind.
Json draft(const std::string& name, const std::string& kind) {
  Json d = workshop();
  d.set("name", Json::string(name)), d.set("order", Json::string(kind));
  return d;
}
Json crowded(Json d) {  // seven positions, each with its boundary rule
  for (const char* p : {"clerk", "scribe", "usher"})
    d = set_at(set_at(d, std::string("/positions/") + p, R"({"held by": ["person"]})"), std::string("/boundary/") + p, R"({"entry": "open", "exit": "free"})");
  return d;
}
Act petition(const std::string& author, const std::string& id, const std::string& kind, const std::string& name, const Json& charter, const Holders& holders, long long turn,
             const std::string& mandate = {}) {
  Act a = act(author, "request", turn, {{"type", "formation"}, {"id", id}, {"kind", kind}, {"name", name}, {"charter", js::dump(charter)}}, mandate);
  a.holders = holders;
  return a;
}
Act consent(const std::string& author, const std::string& id, long long turn, const std::string& mandate = {}) { return act(author, "attest", turn, {{"formation", id}}, mandate); }
Act answer(const std::string& author, const std::string& id, const std::string& outcome, long long turn, const std::string& finding = {}, const std::string& proposal = {}) {
  std::map<std::string, std::string> f = {{"id", id}, {"outcome", outcome}};
  if (!finding.empty()) f["finding"] = finding;
  if (!proposal.empty()) f["proposal"] = proposal;
  return act(author, "answer", turn, f);
}
std::string asked_of(const ch::Briefing& b, const std::string& kind, const std::string& id) {
  for (const auto& w : b.work)
    if (w.kind == kind && w.id == id) return w.what;
  return {};
}
// The group a certificate founds, in a record of its own, its first holders known to it with the group it is formed within.
State born(const Json& charter, const ch::Certificate& cert, const std::string& certificate, ch::Outcome* outcome = nullptr, long long turn = 0) {
  Parties ps;
  for (const char* p : {"sam", "rae", "cy", "dee", "eve", "fay"}) ps.add({p, Kind::person});
  ps.add({cert.within, Kind::community});
  State s(ps, constitutions::read(charter));
  Act f = act(cert.within, "found", turn, {{"community", cert.group}, {"formed within", cert.within}, {"certificate", certificate}});
  f.holders = cert.holders;
  const auto o = ch::step(s, f);
  if (outcome) *outcome = o;
  return s;
}
}  // namespace

int main() {
  calx::verification::Suite s;

  // ---- 1. The part formation in a charter ----
  {
    const auto c = constitutions::read(society());
    const auto faults = constitutions::admission(c);
    Json bad = society();
    bad.set("formation", js::parse(R"({"registrar": "warden", "review": "senate", "term": "leisurely", "silence": "review",
      "kinds": {"guild": {"founders": ["ghost"], "by": {"office": "herald"}}, "league": {"by": {"decision": "acclaim"}}}})"));
    std::size_t named = 0;
    for (const auto& f : constitutions::admission(constitutions::read(bad)))
      for (const char* part : {"kept by an office the constitution lacks: warden", "the body senate", "leisurely", "names the position ghost", "the office herald", "decided by acclaim"})
        named += f.condition == 1 && has(f.reason, part);
    Json keeperless = society();
    keeperless.get("formation")->erase("registrar");
    bool keeper = false;
    for (const auto& f : constitutions::admission(constitutions::read(keeperless))) keeper = keeper || has(f.reason, "none named");
    s.require("a charter that declares how groups are formed within it is admitted when every office, body, decision and tempo its rules name is declared and its register has a "
              "keeper; the part is public, and amended at the level of collective choice",
              faults.empty() && c.formation.kinds.size() == 3 && named == 6 && keeper && constitutions::always_public().count("formation") &&
                  constitutions::level_of_part(c, "formation") == "collective choice",
              (faults.empty() ? std::string() : faults.front().reason) + " named " + std::to_string(named));
  }

  // ---- 2. Formation by rule: petition, consent, register, certificate ----
  Json team = draft("catalogue team", "working group");
  team.set("formation", js::parse(R"({"registrar": "steward", "kinds": {"cell": {"by": "rule"}}})"));
  State hall = founded(society());
  {
    State& st = hall;
    const auto asked = ch::step(st, petition("cy", "f-1", "working group", "catalogue team", team, {{"cy", "steward"}, {"dee", "reviewer"}}, 2));
    const auto open = ch::profile(st);
    const bool waiting = asked.admitted && st.items.at("f-1").status == "open" && st.formed.empty() && open.petitions.size() == 1 && open.petitions[0].awaiting == std::vector<std::string>{"dee"} &&
                         open.petitions[0].findings.empty() && open.petitions[0].decided_by == "rule" && open.petitions[0].due == 4 &&
                         has(asked_of(ch::brief(st, "dee"), "consent", "f-1"), "awaits the consent of dee") && asked_of(ch::brief(st, "cy"), "consent", "f-1").empty() &&
                         asked_of(ch::brief(st, "sam"), "decide", "f-1").empty();
    s.require("a founder petitions to form a working group, its draft charter and first holders in the act; the petition stands open while the other founder's consent is awaited, "
              "the profile shows it with its examination, and the briefing asks that founder alone",
              waiting, asked.reason);
    const auto stranger = ch::step(st, consent("eve", "f-1", 2));
    const auto decided_by_hand = ch::step(st, answer("sam", "f-1", "admitted", 2));
    const std::size_t place = st.acts.size();
    const auto agreed = ch::step(st, consent("dee", "f-1", 3));
    const bool formed = agreed.admitted && st.items.at("f-1").status == "admitted" && st.items.at("f-1").closed_by == "the rule" && st.formed.count("catalogue team") &&
                        st.formed.at("catalogue team").by == "rule" && st.formed.at("catalogue team").place == place && st.formed.at("catalogue team").term == 5 &&
                        st.formed.at("catalogue team").requirements.size() == 2 && st.formed.at("catalogue team").requirements[0].second == "descendants";
    s.require("a consent comes from a founder and from no one else, and no office answers a petition decided by rule; the last consent decides it: the record admits the petition, "
              "and the group stands in the register with what it is formed under (Proposition 47)",
              !stranger.admitted && has(stranger.reason, "first holder") && !decided_by_hand.admitted && has(decided_by_hand.reason, "decided by the record") && formed,
              stranger.reason + " | " + decided_by_hand.reason + " | " + agreed.reason);
    const auto cert = ch::certificate(st, "catalogue team");
    const auto back = cert ? ch::read_certificate(ch::written(*cert)) : std::nullopt;
    std::vector<std::string> prefix;
    for (std::size_t i = 0; cert && i < cert->size; i++) prefix.push_back(passports::leaf(st.journal.entries[i]));
    const auto shown = ch::profile(st);
    s.require("the certificate names the group, the group it is formed within, the petition, the kind, the charter's digest, the admitting act by its place and seal with the head "
              "at it, the first holders, what binds beyond the formation, the term and the upstream chain; written and read again it is the same; the register is in the profile",
              cert && back && cert->group == "catalogue team" && cert->within == "workshop" && cert->item == "f-1" && cert->kind == "working group" &&
                  cert->charter == archeion::fixity::sha256_hex(js::canonical(team)) && cert->place == place && cert->seal == st.journal.entries[place].seal && cert->size == place + 1 &&
                  cert->root == archeion::fixity::hex(archeion::fixity::merkle_root(prefix)) && cert->holders == Holders{{"cy", "steward"}, {"dee", "reviewer"}} && cert->term == 5 &&
                  cert->lineage == std::vector<std::string>{"workshop"} && ch::written(*back) == ch::written(*cert) && shown.groups.size() == 1 && shown.groups[0].name == "catalogue team" &&
                  shown.groups[0].status == "admitted" && shown.petitions.empty() && !ch::certificate(st, "no such group") && !ch::read_certificate("{}"));
  }

  // ---- 3. An examination that fails, and what is refused outright ----
  {
    State st = hall;
    const auto declined = ch::step(st, petition("eve", "f-2", "working group", "big team", crowded(draft("big team", "working group")), {{"eve", "steward"}, {"cy", "reviewer"}}, 4));
    const auto again = ch::step(st, petition("eve", "f-3", "working group", "big team", draft("big team", "working group"), {{"eve", "steward"}, {"cy", "reviewer"}}, 4));
    s.require("under formation by rule a petition whose draft breaches a requirement is entered and declined at once, the requirement and where it fails in its finding, and its "
              "name is free again",
              declined.admitted && st.items.at("f-2").status == "declined" && has(st.items.at("f-2").finding, "positions at most 6") && st.items.at("f-2").closed_by == "the rule" &&
                  !st.formed.count("big team") && again.admitted && st.items.at("f-3").status == "open",
              declined.reason + " | " + st.items.at("f-2").finding);
    State fresh = hall;
    const std::string before = ch::relational_digest(fresh);
    const Json good = draft("audit team", "working group");
    const Holders two = {{"eve", "steward"}, {"cy", "reviewer"}};
    std::vector<std::pair<Act, std::string>> refused;
    refused.push_back({petition("eve", "x-1", "empire", "audit team", good, two, 4), "no groups of kind empire"});
    refused.push_back({petition("eve", "x-2", "working group", "9 lives", good, two, 4), "begins with a letter"});
    refused.push_back({petition("eve", "x-3", "working group", "workshop", good, two, 4), "this group's own"});
    refused.push_back({petition("eve", "x-4", "working group", "catalogue team", good, two, 4), "taken by a group formed here"});
    refused.push_back({petition("eve", "x-5", "working group", "audit team", good, {{"eve", "steward"}, {"zed", "reviewer"}}, 4), "zed is not known"});
    refused.push_back({petition("eve", "x-6", "working group", "audit team", good, {{"cy", "steward"}, {"dee", "reviewer"}}, 4), "among the first holders"});
    refused.push_back({petition("eve", "f-1", "working group", "audit team", good, two, 4), "an identifier of its own"});
    refused.push_back({petition("eve", "x-7", "working group", "audit team", good, {}, 4), "names the first holders"});
    Act not_json = petition("eve", "x-8", "working group", "audit team", good, two, 4);
    not_json.fields["charter"] = "{not json";
    refused.push_back({not_json, "is not JSON"});
    Act a_list = not_json;
    a_list.fields["charter"] = "[1]";
    refused.push_back({a_list, "no JSON object"});
    std::size_t right = 0;
    std::string first;
    for (const auto& [a, saying] : refused) {
      const auto o = ch::step(fresh, a);
      const bool ok = !o.admitted && has(o.reason, saying);
      right += ok;
      if (!ok && first.empty()) first = saying + ": " + o.reason;
    }
    State none = founded(workshop());
    const auto nowhere = ch::step(none, petition("cy", "x-9", "working group", "audit team", good, {{"cy", "steward"}}, 2));
    s.require("a petition of an unknown kind, of a name ill formed, the group's own or taken, with an unknown first holder, by one who is no first holder, under a used identifier, "
              "with no first holders or no charter that reads is refused, and so is any petition where the charter declares no formation; each refusal changes nothing",
              right == refused.size() && ch::relational_digest(fresh) == before && !nowhere.admitted && has(nowhere.reason, "declares no formation"),
              std::to_string(right) + " of " + std::to_string(refused.size()) + (first.empty() ? "" : "; first: " + first) + " | " + nowhere.reason);
  }

  // ---- 4. Formation by an office: recusal, return, revision, admission ----
  {
    State st = hall;
    const Json guild = draft("binders guild", "guild");
    const auto asked = ch::step(st, petition("rae", "g-1", "guild", "binders guild", guild, {{"rae", "steward"}, {"dee", "reviewer"}}, 4));
    const auto own = ch::step(st, answer("rae", "g-1", "admitted", 4));
    const auto not_office = ch::step(st, answer("eve", "g-1", "declined", 4, "no"));
    const auto too_soon = ch::step(st, answer("sam", "g-1", "admitted", 4));
    const auto bare = ch::step(st, answer("sam", "g-1", "returned", 4));
    const std::string asks_sam = asked_of(ch::brief(st, "sam"), "decide", "g-1");
    const auto returned = ch::step(st, answer("sam", "g-1", "returned", 4, "name founders who may found a guild"));
    const std::string asks_rae = asked_of(ch::brief(st, "rae"), "revise", "g-1");
    s.require("a petition left to the registrar is decided by no party to it and by no one outside the office; it is admitted only when its examination passes, the finding named; "
              "it is returned with what is to be mended, and the briefing tells the office and then the petitioner what awaits them",
              asked.admitted && !own.admitted && has(own.reason, "a party to the petition") && !not_office.admitted && has(not_office.reason, "the office steward") && !too_soon.admitted &&
                  has(too_soon.reason, "dee may not found") && !bare.admitted && has(asks_sam, "finds 1 to mend") && returned.admitted && st.items.at("g-1").status == "returned" &&
                  has(asks_rae, "was returned: name founders"),
              own.reason + " | " + not_office.reason + " | " + too_soon.reason + " | " + asks_sam + " | " + asks_rae);
    ch::step(st, consent("dee", "g-1", 4));
    Act revision = act("rae", "request", 5, {{"type", "formation"}, {"revises", "g-1"}, {"charter", js::dump(guild)}});
    revision.holders = {{"rae", "steward"}, {"rae", "reviewer"}};
    const auto not_hers = [&] {
      Act other = revision;
      other.author = "eve";
      return ch::step(st, other);
    }();
    const auto revised = ch::step(st, revision);
    const bool cleared = revised.admitted && st.petitions.at("g-1").consents.empty() && st.petitions.at("g-1").revisions == 1 && st.items.at("g-1").status == "open" && st.items.at("g-1").due == 7;
    const auto no_reason = ch::step(st, answer("sam", "g-1", "declined", 5));
    const auto admitted = ch::step(st, answer("sam", "g-1", "admitted", 5));
    s.require("its petitioner, and no other, revises a returned petition: the draft and first holders are replaced, the consents given to the earlier draft fall, its term runs "
              "again; a refusal states its reason; the office then admits it and the group stands in the register",
              !not_hers.admitted && cleared && !no_reason.admitted && has(no_reason.reason, "stated reason") && admitted.admitted && st.formed.at("binders guild").by == "office" &&
                  st.items.at("g-1").closed_by == "sam" && st.formed.at("binders guild").requirements.size() == 1,
              not_hers.reason + " | " + revised.reason + " | " + no_reason.reason + " | " + admitted.reason);
  }

  // ---- 5. Silence past the term, review of a refusal, withdrawal ----
  {
    State st = hall;
    ch::step(st, petition("rae", "g-2", "guild", "printers guild", draft("printers guild", "guild"), {{"rae", "steward"}, {"sam", "reviewer"}}, 4));
    ch::step(st, consent("sam", "g-2", 4));
    const auto recused = ch::step(st, answer("sam", "g-2", "admitted", 4));
    const auto early = ch::step(st, answer("cy", "g-2", "admitted", 6));
    const std::string asks_cy = asked_of(ch::brief(st, "cy", {}, {}, 7), "decide", "g-2");
    const auto late = ch::step(st, answer("cy", "g-2", "admitted", 7));
    s.require("where the registrar is itself a founder it may not decide; past the petition's term the review body decides in the office's place, as the rule of silence says, and "
              "not before",
              !recused.admitted && has(recused.reason, "a party to the petition") && !early.admitted && has(early.reason, "the office steward") && has(asks_cy, "its examination passes") &&
                  late.admitted && st.formed.at("printers guild").by == "review" && ch::profile(st).petitions.empty(),
              recused.reason + " | " + early.reason + " | " + late.reason);
    ch::step(st, petition("rae", "g-3", "guild", "weavers guild", draft("weavers guild", "guild"), {{"rae", "steward"}}, 7));
    ch::step(st, answer("sam", "g-3", "declined", 7, "no need is shown"));
    const auto by_other = ch::step(st, act("eve", "request", 7, {{"type", "formation"}, {"reviews", "g-3"}}));
    const auto sought = ch::step(st, act("rae", "request", 7, {{"type", "formation"}, {"reviews", "g-3"}}));
    const auto outside = ch::step(st, answer("fay", "g-3", "upheld", 7));
    const auto upheld = ch::step(st, answer("dee", "g-3", "upheld", 7));
    const auto twice = ch::step(st, act("rae", "request", 7, {{"type", "formation"}, {"reviews", "g-3"}}));
    ch::step(st, petition("rae", "g-4", "guild", "weavers guild", draft("weavers guild", "guild"), {{"rae", "steward"}}, 8));
    ch::step(st, answer("sam", "g-4", "declined", 8, "no need is shown"));
    ch::step(st, act("rae", "request", 8, {{"type", "formation"}, {"reviews", "g-4"}}));
    const auto overturned = ch::step(st, answer("cy", "g-4", "admitted", 8));
    s.require("its petitioner asks the review body to review a refusal; a member of that body upholds it, after which it stands, or admits the petition, which then stands in the "
              "register as admitted on review",
              !by_other.admitted && sought.admitted && !outside.admitted && upheld.admitted && st.items.at("g-3").status == "upheld" && !twice.admitted && overturned.admitted &&
                  st.formed.at("weavers guild").by == "review" && st.formed.at("weavers guild").item == "g-4",
              by_other.reason + " | " + outside.reason + " | " + twice.reason + " | " + overturned.reason);
    ch::step(st, petition("rae", "g-5", "guild", "dyers guild", draft("dyers guild", "guild"), {{"rae", "steward"}}, 8));
    const auto not_his = ch::step(st, act("cy", "cancel", 8, {{"formation", "g-5"}}));
    const auto withdrawn = ch::step(st, act("rae", "cancel", 8, {{"formation", "g-5"}}));
    const auto after = ch::step(st, answer("sam", "g-5", "admitted", 8));
    s.require("a petition is withdrawn by its petitioner and by no one else, and is decided no more",
              !not_his.admitted && withdrawn.admitted && st.items.at("g-5").status == "withdrawn" && !after.admitted && has(after.reason, "withdrawn"), not_his.reason + " | " + after.reason);
    // The rule of silence that admits: past the term a petition whose examination passes stands admitted when its petitioner presses it.
    Json tacit = society();
    tacit.get("formation")->set("silence", Json::string("admitted"));
    State quiet = founded(tacit);
    ch::step(quiet, petition("rae", "t-1", "guild", "silent guild", draft("silent guild", "guild"), {{"rae", "steward"}}, 2));
    const auto pressed_early = ch::step(quiet, act("rae", "request", 4, {{"type", "formation"}, {"silence", "t-1"}}));
    const auto pressed = ch::step(quiet, act("rae", "request", 5, {{"type", "formation"}, {"silence", "t-1"}}));
    s.require("where silence admits, a petition undecided past its term stands admitted when its petitioner presses the rule and its examination passes, and not before the term",
              !pressed_early.admitted && has(pressed_early.reason, "has not passed") && pressed.admitted && quiet.formed.at("silent guild").by == "silence" &&
                  quiet.items.at("t-1").closed_by == "the silence",
              pressed_early.reason + " | " + pressed.reason);
  }

  // ---- 6. Formation by a decision of a body ----
  {
    State st = hall;
    const Json league = draft("northern league", "league");
    const auto alone = ch::step(st, petition("fay", "l-0", "league", "lonely league", draft("lonely league", "league"), {{"fay", "steward"}}, 4));
    const auto ex0 = ch::examine(st, st.items.at("l-0"), st.petitions.at("l-0"));
    ch::step(st, petition("fay", "l-1", "league", "northern league", league, {{"fay", "steward"}, {"eve", "reviewer"}}, 4));
    ch::step(st, consent("eve", "l-1", 4));
    const auto bare = ch::step(st, answer("sam", "l-1", "admitted", 4));
    ch::step(st, act("sam", "propose", 4, {{"id", "p-other"}, {"decision", "charter a league"}, {"change.form", "l-0"}}));
    ch::step(st, act("sam", "propose", 4, {{"id", "p-l1"}, {"decision", "charter a league"}, {"change.form", "l-1"}}));
    const auto another = ch::step(st, answer("sam", "l-1", "admitted", 4, {}, "p-other"));
    const auto unpassed = ch::step(st, answer("sam", "l-1", "admitted", 4, {}, "p-l1"));
    for (const char* voter : {"sam", "rae", "cy"}) ch::step(st, act(voter, "vote", 4, {{"id", "p-l1"}, {"value", "yes"}}));
    const auto by_member = ch::step(st, answer("cy", "l-0", "declined", 4, "one founder"));
    const auto by_registrar = ch::step(st, answer("sam", "l-0", "declined", 4, "a league has two founders at least"));
    const auto admitted = ch::step(st, answer("cy", "l-1", "admitted", 4, {}, "p-l1"));
    s.require("a league is formed by anyone the society knows, of two persons at least, the examination naming a petition that has too few; its admission names a proposal under "
              "the declared decision that forms this petition and has passed, entered by a member of the body; a refusal is entered by the registrar",
              alone.admitted && ex0.findings.size() == 1 && has(ex0.findings[0], "at least 2") && !bare.admitted && has(bare.reason, "names a proposal") && !another.admitted &&
                  has(another.reason, "forms another") && !unpassed.admitted && !by_member.admitted && has(by_member.reason, "by the office steward") && by_registrar.admitted &&
                  admitted.admitted && st.formed.at("northern league").by == "decision" && st.proposals.at("p-l1").status == "adopted" && st.formed.at("northern league").requirements.empty(),
              bare.reason + " | " + another.reason + " | " + unpassed.reason + " | " + by_member.reason + " | " + admitted.reason);
  }

  // ---- 6b. A body's count is the body's: its founders vote in it, and one of them enters it ----
  {
    State st = hall;
    ch::step(st, petition("sam", "l-2", "league", "southern league", draft("southern league", "league"), {{"sam", "steward"}, {"rae", "reviewer"}}, 4));
    ch::step(st, consent("rae", "l-2", 4));
    const std::string awaited = asked_of(ch::brief(st, "rae", {}, {}, 4), "decide", "l-2");
    const auto own_judgment = ch::step(st, answer("sam", "l-2", "declined", 4, "on second thoughts"));
    ch::step(st, act("sam", "propose", 4, {{"id", "p-l2"}, {"decision", "charter a league"}, {"change.form", "l-2"}}));
    const std::string vote_asked = asked_of(ch::brief(st, "rae", {}, {}, 4), "vote", "p-l2");
    const auto early = ch::step(st, answer("rae", "l-2", "admitted", 4, {}, "p-l2"));
    const auto by_sam = ch::step(st, act("sam", "vote", 4, {{"id", "p-l2"}, {"value", "yes"}}));
    const auto by_rae = ch::step(st, act("rae", "vote", 4, {{"id", "p-l2"}, {"value", "yes"}}));
    ch::step(st, act("cy", "vote", 4, {{"id", "p-l2"}, {"value", "yes"}}));
    const std::string carried = asked_of(ch::brief(st, "rae", {}, {}, 4), "decide", "l-2");
    const auto bare = ch::step(st, answer("rae", "l-2", "admitted", 4));
    const auto entered = ch::step(st, answer("rae", "l-2", "admitted", 4, {}, "p-l2"));
    s.require("where a body decides by its count the decision is the body's: founders who are its members vote in it as the authors of a bill vote on their bill, every member is "
              "told what the petition awaits of the body, and once the count has passed any member enters the admission, a founder among them, the entry adding no judgment; "
              "a judgment of one party stays closed to a party (the registrar declines no petition of its own), and no entry stands without the count",
              has(awaited, "awaits a proposal under charter a league that forms it: its examination passes") && !own_judgment.admitted &&
                  has(own_judgment.reason, "a party to the petition may not decide it") && has(vote_asked, "the proposal to form southern league, a group of kind league,") && !early.admitted &&
                  by_sam.admitted && by_rae.admitted && has(carried, "was carried under charter a league by the proposal p-l2 and awaits the entry of its admission") && !bare.admitted &&
                  has(bare.reason, "a party to the petition may not decide it") && entered.admitted && st.formed.count("southern league") && st.formed.at("southern league").by == "decision" &&
                  st.proposals.at("p-l2").status == "adopted",
              awaited + " | " + own_judgment.reason + " | " + vote_asked + " | " + early.reason + " | " + carried + " | " + bare.reason + " | " + entered.reason);
  }

  // ---- 7. The limit, the registrar's reports, an operative founder ----
  {
    State st = hall;
    ch::step(st, petition("cy", "w-2", "working group", "review team", draft("review team", "working group"), {{"cy", "steward"}, {"eve", "reviewer"}}, 4));
    ch::step(st, consent("eve", "w-2", 4));
    const auto third = ch::step(st, petition("dee", "w-3", "working group", "audit team", draft("audit team", "working group"), {{"dee", "steward"}, {"eve", "reviewer"}}, 4));
    const auto by_other = ch::step(st, act("cy", "report", 5, {{"formed", "review team"}, {"status", "ended"}}));
    const auto unknown = ch::step(st, act("sam", "report", 5, {{"formed", "no team"}, {"status", "ended"}}));
    const auto founded_now = ch::step(st, act("sam", "report", 5, {{"formed", "review team"}, {"status", "founded"}}));
    const auto founded_twice = ch::step(st, act("sam", "report", 5, {{"formed", "review team"}, {"status", "founded"}}));
    const auto ended = ch::step(st, act("sam", "report", 5, {{"formed", "review team"}, {"status", "ended"}}));
    const auto fourth = ch::step(st, petition("dee", "w-4", "working group", "audit team", draft("audit team", "working group"), {{"dee", "steward"}, {"eve", "reviewer"}}, 5));
    ch::step(st, consent("eve", "w-4", 5));
    s.require("no more groups of a kind stand than its limit: a third working group is declined by the rule; the registrar, and no one else, reports a group founded and then ended, "
              "after which the place is free and a petition is admitted",
              st.formed.count("review team") && third.admitted && st.items.at("w-3").status == "declined" && has(st.items.at("w-3").finding, "the limit of 2") && !by_other.admitted &&
                  !unknown.admitted && founded_now.admitted && !founded_twice.admitted && ended.admitted && st.formed.at("review team").status == "ended" && fourth.admitted &&
                  st.formed.count("audit team") && st.formed.at("audit team").item == "w-4",
              st.items.at("w-3").finding + " | " + by_other.reason + " | " + founded_twice.reason);
    // An operative founds under a mandate that covers the kind found, its principal answering.
    State agents = hall;
    Act weak = act("cy", "mandate", 4), strong = act("cy", "mandate", 4);
    weak.grant = Mandate{"m-weak", "cy", "cy/bot", {"request", "attest"}, {}, {}, 0, 1000};
    strong.grant = Mandate{"m-found", "cy", "cy/bot", {"request", "attest", "found"}, {}, {}, 0, 1000};
    ch::step(agents, weak), ch::step(agents, strong);
    const Holders mixed = {{"cy/bot", "contributor"}, {"cy", "steward"}, {"dee", "reviewer"}};
    const auto without = ch::step(agents, petition("cy/bot", "a-1", "working group", "agents team", draft("agents team", "working group"), mixed, 4, "m-weak"));
    const auto with = ch::step(agents, petition("cy/bot", "a-1", "working group", "agents team", draft("agents team", "working group"), mixed, 4, "m-found"));
    const auto ex = ch::examine(agents, agents.items.at("a-1"), agents.petitions.at("a-1"));
    ch::step(agents, consent("dee", "a-1", 4));
    s.require("an operative petitions to form a group only under a mandate that covers the kind found; it then speaks for itself and for the party that answers for it, whose "
              "consent is not asked again, and the other founder's is",
              !without.admitted && has(without.reason, "covers the kind found") && with.admitted && ex.passes() && ex.awaiting == std::vector<std::string>{"dee"} &&
                  agents.items.at("a-1").bearer == "cy" && agents.formed.count("agents team"),
              without.reason + " | " + with.reason);
  }

  // ---- 8. The birth of the group ----
  const auto cert = *ch::certificate(hall, "catalogue team");
  const std::string certificate = ch::written(cert);
  ch::Outcome birth;
  State team_state = born(team, cert, certificate, &birth);
  {
    ch::Outcome wrong_charter, wrong_holders, breaching, none, elsewhere;
    born(set_at(team, "/purpose", R"("Another purpose.")"), cert, certificate, &wrong_charter);
    {
      Parties ps;
      for (const char* p : {"cy", "dee", "eve"}) ps.add({p, Kind::person});
      ps.add({"workshop", Kind::community});
      State x(ps, constitutions::read(team));
      Act f = act("workshop", "found", 0, {{"community", "catalogue team"}, {"formed within", "workshop"}, {"certificate", certificate}});
      f.holders = {{"cy", "steward"}, {"eve", "reviewer"}};
      wrong_holders = ch::step(x, f);
      State y(ps, constitutions::read(team));
      Act g = act("workshop", "found", 0, {{"community", "catalogue team"}, {"formed within", "workshop"}});
      g.holders = cert.holders;
      none = ch::step(y, g);
      State z(ps, constitutions::read(team));
      Act h = act("workshop", "found", 0, {{"community", "catalogue team"}, {"formed within", "another hall"}, {"certificate", certificate}});
      h.holders = cert.holders;
      elsewhere = ch::step(z, h);
    }
    ch::Certificate strict = cert;
    strict.requirements.push_back({"positions at most 2", "amendments"});
    born(team, strict, ch::written(strict), &breaching);
    s.require("the group's first act is its founding, which carries the certificate: it is admitted when the charter is the one the certificate names, the first holders are "
              "those it names and the charter satisfies what the group is formed under, and refused otherwise, as is a founding within a group that carries none",
              birth.admitted && team_state.origin.formed && team_state.origin.within == "workshop" && team_state.origin.requirements.size() == 2 && team_state.origin.descending.size() == 2 &&
                  team_state.origin.term == 5 && team_state.origin.lineage == std::vector<std::string>{"workshop"} && team_state.holds("cy", "steward") && team_state.community == "catalogue team" &&
                  !wrong_charter.admitted && has(wrong_charter.reason, "not the one its certificate names") && !wrong_holders.admitted && has(wrong_holders.reason, "first holders") &&
                  !none.admitted && has(none.reason, "carries the certificate") && !elsewhere.admitted && !breaching.admitted && has(breaching.reason, "positions at most 2"),
              birth.reason + " | " + wrong_charter.reason + " | " + wrong_holders.reason + " | " + none.reason + " | " + elsewhere.reason + " | " + breaching.reason);
    const auto shown = ch::profile(team_state);
    s.require("the profile of the new group says what it was formed within, as what kind, its upstream chain and the turn at which it ends",
              shown.formed_within == "workshop" && shown.formed_as == "working group" && shown.lineage == std::vector<std::string>{"workshop"} && shown.ends == 6 && ch::profile(hall).ends == -1);
  }

  // ---- 9. What a group is formed under binds its amendments, and the groups within it ----
  {
    State st = team_state;
    auto adopt = [&](const std::string& id, const Json& to, long long& turn) -> std::string {
      const auto o = ch::step(st, act("cy", "propose", turn, {{"id", id}, {"level", "constitutional"}, {"change.patch", js::dump(js::diff(st.rules.source, to, true))}}));
      if (!o.admitted) return o.reason;
      for (const char* voter : {"cy", "dee"}) ch::step(st, act(voter, "vote", turn, {{"id", id}, {"value", "yes"}}));
      turn += 3;
      const auto a = ch::step(st, act("cy", "amend", turn, {{"id", id}}));
      return a.admitted ? std::string() : a.reason;
    };
    long long turn = 1;
    const std::string breach = adopt("b-crowd", crowded(st.rules.source), turn);
    const std::string fine = adopt("b-clerk", set_at(set_at(st.rules.source, "/positions/clerk", R"({"held by": ["person"]})"), "/boundary/clerk", R"({"entry": "open", "exit": "free"})"), turn);
    s.require("an amendment that would breach a requirement the group was formed under is refused by the group's own fold, the requirement named; one that keeps it is adopted",
              has(breach, "would breach what the group was formed under") && has(breach, "positions at most 6") && fine.empty() && st.rules.positions.count("clerk"), breach + " | " + fine);
    // The league's requirement bound its formation alone: its later amendments are free of it.
    State hall2 = hall;
    const Json league = draft("northern league", "league");
    ch::step(hall2, petition("fay", "l-1", "league", "northern league", league, {{"fay", "steward"}, {"eve", "reviewer"}}, 4));
    ch::step(hall2, consent("eve", "l-1", 4));
    ch::step(hall2, act("sam", "propose", 4, {{"id", "p-l1"}, {"decision", "charter a league"}, {"change.form", "l-1"}}));
    for (const char* voter : {"sam", "rae", "cy"}) ch::step(hall2, act(voter, "vote", 4, {{"id", "p-l1"}, {"value", "yes"}}));
    ch::step(hall2, answer("sam", "l-1", "admitted", 4, {}, "p-l1"));
    const auto lc = *ch::certificate(hall2, "northern league");
    ch::Outcome lb;
    State lst = born(league, lc, ch::written(lc), &lb);
    ch::step(lst, act("fay", "propose", 1, {{"id", "more"}, {"level", "operational"}, {"change.receiving", "99"}}));
    for (const char* voter : {"fay", "eve"}) ch::step(lst, act(voter, "vote", 1, {{"id", "more"}, {"value", "yes"}}));
    const auto freer = ch::step(lst, act("fay", "amend", 2, {{"id", "more"}}));
    s.require("a requirement that binds the formation alone is carried by no certificate and binds no later amendment",
              lb.admitted && lc.requirements.empty() && lst.origin.requirements.empty() && lst.origin.term == -1 && freer.admitted && lst.rules.receiving_per_round == 99, lb.reason + " | " + freer.reason);
    // The working group's requirements descend: a cell formed within it is held to them, and its certificate carries them on.
    State ts = team_state;
    const auto crowded_cell = ch::step(ts, petition("cy", "c-1", "cell", "cell one", crowded(draft("cell one", "cell")), {{"cy", "steward"}}, 1));
    const auto cell = ch::step(ts, petition("cy", "c-2", "cell", "cell one", draft("cell one", "cell"), {{"cy", "steward"}}, 1));
    const auto cc = ch::certificate(ts, "cell one");
    s.require("requirements that descend bind every group formed within the group they were set on: a cell that breaches one is declined by its own upstream group's record, a "
              "cell that keeps them is formed, and its certificate carries them on with the upstream chain",
              crowded_cell.admitted && ts.items.at("c-1").status == "declined" && has(ts.items.at("c-1").finding, "formed under for every group within it") && cell.admitted && cc &&
                  cc->requirements.size() == 2 && cc->requirements[0].second == "descendants" && cc->lineage == std::vector<std::string>{"workshop", "catalogue team"} && cc->within == "catalogue team",
              ts.items.at("c-1").finding + " | " + cell.reason);
  }

  // ---- 10. The end of a group ----
  {
    State st = team_state;
    const auto within_term = ch::step(st, act("eve", "join", 5, {{"position", "contributor"}}));
    const auto past_term = ch::step(st, act("fay", "join", 6, {{"position", "contributor"}}));
    const auto petition_late = ch::step(st, petition("cy", "c-9", "cell", "late cell", draft("late cell", "cell"), {{"cy", "steward"}}, 6));
    const auto leaves = ch::step(st, act("eve", "leave", 6, {{"position", "contributor"}}));
    const auto says = ch::step(st, act("cy", "say", 7));
    s.require("a group formed for a term ends when the term has run: its record then admits only what winds it up, a leaving and a word, and no entry and no petition",
              within_term.admitted && !past_term.admitted && has(past_term.reason, "the group ended at turn 6") && !petition_late.admitted && leaves.admitted && says.admitted &&
                  ch::ended_at(st) == 6 && ch::ended(st, 6) && !ch::ended(st, 5),
              past_term.reason + " | " + leaves.reason + " | " + says.reason);
    State free = founded(society());
    const auto low = ch::step(free, act("sam", "propose", 2, {{"id", "end-low"}, {"level", "operational"}, {"change.dissolve", "its work is done"}}));
    const auto mixed = ch::step(free, act("sam", "propose", 2, {{"id", "end-mixed"}, {"level", "constitutional"}, {"change.dissolve", "its work is done"}, {"change.receiving", "9"}}));
    const auto mute = ch::step(free, act("sam", "propose", 2, {{"id", "end-mute"}, {"level", "constitutional"}, {"change.dissolve", ""}}));
    ch::step(free, act("sam", "propose", 2, {{"id", "end"}, {"level", "constitutional"}, {"title", "The society dissolved"}, {"change.dissolve", "its work is done"}}));
    for (const char* voter : {"sam", "rae", "cy", "dee", "eve"}) ch::step(free, act(voter, "vote", 2, {{"id", "end"}, {"value", "yes"}}));
    const auto bill = ch::profile(free).bills;
    const auto early = ch::step(free, act("sam", "amend", 3, {{"id", "end"}}));
    const auto before = ch::step(free, act("fay", "join", 5, {{"position", "contributor"}}));
    const auto dissolved = ch::step(free, act("sam", "amend", 5, {{"id", "end"}}));
    const auto after = ch::step(free, act("fay", "join", 5, {{"position", "contributor"}}));
    const auto winding = ch::step(free, act("eve", "leave", 5, {{"position", "all"}}));
    s.require("a group ends by its own decision under its constitutional rule of amendment, proposed by itself with its reason; the dissolution is an enactment, and from it on "
              "the record admits only what winds the group up",
              !low.admitted && has(low.reason, "constitutional rule") && !mixed.admitted && !mute.admitted && bill.size() == 1 && bill[0].parts == std::vector<std::string>{"dissolution"} &&
                  !early.admitted && before.admitted && dissolved.admitted && free.ended == 5 && free.ended_reason == "its work is done" && free.enactments.size() == 1 &&
                  free.enactments[0].level == "constitutional" && free.enactments[0].parts == std::vector<std::string>{"dissolution"} && !after.admitted &&
                  has(after.reason, "the group ended at turn 5") && winding.admitted && ch::profile(free).ends == 5,
              low.reason + " | " + mixed.reason + " | " + mute.reason + " | " + early.reason + " | " + dissolved.reason + " | " + after.reason);
  }

  // ---- 11. An amendment under an open petition ----
  {
    State st = hall;
    ch::step(st, petition("rae", "g-9", "guild", "glaziers guild", draft("glaziers guild", "guild"), {{"rae", "steward"}}, 4));
    Json without = st.rules.source;
    without.get("formation")->get("kinds")->erase("guild");
    const auto removed = ch::step(st, act("sam", "propose", 4, {{"id", "no-guilds"}, {"level", "collective choice"}, {"change.patch", js::dump(js::diff(st.rules.source, without, true))}}));
    ch::step(st, act("rae", "cancel", 4, {{"formation", "g-9"}}));
    const auto then = ch::step(st, act("sam", "propose", 4, {{"id", "no-guilds"}, {"level", "collective choice"}, {"change.patch", js::dump(js::diff(st.rules.source, without, true))}}));
    s.require("a bill that removes the formation of a kind under an open petition of that kind is refused, the petition named, and proposed once the petition is withdrawn",
              !removed.admitted && has(removed.reason, "g-9") && then.admitted, removed.reason + " | " + then.reason);
  }

  // ---- 12. Random runs (Proposition 47) ----
  {
    calx::random::Stream r(20261202, 47, 0, 0);
    const std::vector<std::string> people = {"sam", "rae", "cy", "dee", "eve", "fay"};
    std::size_t steps = 0, refused = 0, inert = 0, readings = 0, sound = 0, declined = 0;
    std::string first;
    for (int run = 0; run < 60; run++) {
      State st = founded(society());
      std::vector<std::string> ids;
      for (int k = 0; k < 40; k++) {
        const long long turn = 2 + k / 4;
        Act a;
        const long long form = between(r, 0, 9);
        if (form <= 3 || ids.empty()) {
          const std::string id = "p-" + std::to_string(run) + "-" + std::to_string(k), name = "team " + std::string(1, static_cast<char>('a' + between(r, 0, 5)));
          const std::string author = people[between(r, 0, 5)];
          Holders holders = {{author, "steward"}};
          if (between(r, 0, 3) > 0) holders.push_back({people[between(r, 0, 5)], "reviewer"});
          if (between(r, 0, 4) == 0) holders.push_back({people[between(r, 0, 5)], "contributor"});
          Json charter = draft(name, "working group");
          if (between(r, 0, 3) == 0) charter = crowded(charter);
          if (between(r, 0, 5) == 0) charter.set("order", Json::string("guild"));
          a = petition(author, id, "working group", name, charter, holders, turn);
          ids.push_back(id);
        } else if (form <= 6) a = consent(people[between(r, 0, 5)], ids[between(r, 0, static_cast<long long>(ids.size()) - 1)], turn);
        else if (form == 7) a = act(people[between(r, 0, 5)], "cancel", turn, {{"formation", ids[between(r, 0, static_cast<long long>(ids.size()) - 1)]}});
        else if (form == 8 && !st.formed.empty()) {
          auto it = st.formed.begin();
          std::advance(it, between(r, 0, static_cast<long long>(st.formed.size()) - 1));
          a = act(between(r, 0, 3) > 0 ? "sam" : "cy", "report", turn, {{"formed", it->first}, {"status", between(r, 0, 1) ? "ended" : "founded"}});
        } else a = consent(people[between(r, 0, 5)], ids.back(), turn);
        const std::string before = ch::relational_digest(st);
        const std::size_t length = st.acts.size();
        const auto o = ch::step(st, a);
        steps++;
        if (!o.admitted) {
          refused++;
          const bool same = ch::relational_digest(st) == before && st.acts.size() == length;
          inert += same;
          if (!same && first.empty()) first = "a refused act changed the state: " + o.reason;
        } else if (a.kind == "request" && st.items.at(a.field("id")).status == "declined")
          declined++;
        // Every group in the register was formed as its rule asks: its draft reads, is admitted, is named and ordered as the petition
        // says and keeps each requirement; its founders are two at least, each holding a position here, and each consented or was the
        // petitioner; no more stand than the limit.
        long long standing = 0;
        for (const auto& [name, f] : st.formed) {
          standing += f.status != "ended";
          const auto& p = st.petitions.at(f.item);
          const auto& item = st.items.at(f.item);
          const Json doc = js::parse(p.charter);
          const auto c = constitutions::read(doc);
          bool ok = item.status == "admitted" && c.name == name && c.order == "working group" && constitutions::admission(c).empty() && f.digest == archeion::fixity::sha256_hex(js::canonical(doc));
          for (const auto& q : st.rules.formation.kinds.at("working group").asks) ok = ok && fm::holds(q, doc);
          const auto who = ch::founders(p);
          ok = ok && who.size() >= 2;
          for (const auto& party : who) ok = ok && (party == item.author || p.consents.count(party));
          if (!ok && first.empty()) first = "the group " + name + " stands in the register against its rule (run " + std::to_string(run) + ")";
          sound += ok, readings++;
        }
        if (standing > 2 && first.empty()) first = "more than two working groups stand (run " + std::to_string(run) + ")";
      }
    }
    s.require("on 60 random runs of petitions, consents, withdrawals and reports, every group that stands in the register has a draft that reads, is admitted and keeps each "
              "requirement of its rule, two founders at least, each consenting; never more than the limit stand; and every refused act leaves the state as it was (Proposition 47)",
              steps == 2400 && first.empty() && refused > 300 && inert == refused && readings > 200 && sound == readings && declined > 100,
              std::to_string(sound) + " of " + std::to_string(readings) + " register readings sound, " + std::to_string(inert) + " of " + std::to_string(refused) + " refusals inert, " +
                  std::to_string(declined) + " declined by the rule" + (first.empty() ? "" : "; " + first));
  }

  // ---- 13. The base taxonomy's sixth version ----
  {
    namespace bh = thesmos::behaviour;
    const auto direct = bh::revision_faults(bh::fifth_base(), bh::base());
    const auto by_kategoria = bh::admit_revision(bh::fifth_base(), bh::base());
    calx::random::Stream r(20261202, 50, 0, 0);
    int carried = 0;
    const auto& v5 = bh::fifth_base();
    for (int trial = 0; trial < 50; trial++) {
      kategoria::ontologies::Record rec;
      for (int k = 0; k < 12; k++) {
        kategoria::ontologies::Fact f;
        f.id = "fact" + std::to_string(k), f.text = f.id;
        if (r.below(4) == 0) f.kind = "petition", f.axes["force"] = "directive";
        else {
          const auto& p = v5.primitives[r.below(v5.primitives.size())];
          f.kind = bh::ident(p.kind), f.axes["force"] = std::string(acts::word(p.force));
        }
        rec.facts.push_back(std::move(f));
      }
      const auto m = bh::carry(rec, v5, bh::base());
      carried += m.lost.empty() && m.problems.empty() && bh::carried_as_extension(rec, v5, bh::base()).holds();
    }
    const bh::Part& b = bh::base();
    s.require("the base's sixth version, with groups an effect primitive, the end of a group at its term an effect by law, and the declared kinds form and consent, is a "
              "revision of the fifth admitted directly and by kategoria, renaming nothing; 50 random records of the fifth carry to it as the left Kan extension (Proposition 50)",
              direct.empty() && by_kategoria.admitted() && carried == 50 && b.version == 6 && b.effect("group") && bh::primitive_of(b, "form") == "request" &&
                  bh::primitive_of(b, "consent") == "attest" && b.declared_kind("form")->fixed.at("type") == "formation" && bh::faults(b).empty(),
              direct.empty() ? std::to_string(carried) + " carried" : direct.front());
    State st = founded(society());
    Act form = act("cy", "form", 2, {{"id", "k-1"}, {"kind", "working group"}, {"name", "kind team"}, {"charter", js::dump(draft("kind team", "working group"))}});
    form.holders = {{"cy", "steward"}, {"dee", "reviewer"}};
    const auto asked = ch::step(st, form);
    const auto half = ch::step(st, act("cy", "form", 2, {{"id", "k-2"}, {"kind", "working group"}}));
    const auto agreed = ch::step(st, act("dee", "consent", 2, {{"formation", "k-1"}}));
    s.require("a petition written as the declared kind form, and a consent written as the declared kind consent, are read as the request and the attestation they count as; a "
              "form that lacks its name or its charter does not meet the kind's conditions",
              asked.admitted && !half.admitted && has(half.reason, "condition of form") && agreed.admitted && st.formed.count("kind team") && st.acts[st.acts.size() - 2].kind == "form",
              asked.reason + " | " + half.reason + " | " + agreed.reason);
  }

  // ---- 14. Upstream law persists (Proposition 52) ----
  {
    calx::random::Stream r(20261202, 52, 0, 0);
    ch::Certificate lasting = cert;
    lasting.term = -1;
    std::size_t bills = 0, adopted = 0, breaches = 0, kept = 0;
    for (int run = 0; run < 20; run++) {
      State x = born(team, lasting, ch::written(lasting));
      long long turn = 1;
      int extra = 0;
      for (int k = 0; k < 12; k++) {
        Json next = x.rules.source;
        const long long form = between(r, 0, 3);
        if (form <= 1) {
          const std::string p = "seat " + std::to_string(run) + " " + std::to_string(k);
          next = set_at(set_at(next, "/positions/" + p, R"({"held by": ["person"]})"), "/boundary/" + p, R"({"entry": "open", "exit": "free"})");
        } else if (form == 2 && extra > 0) {
          for (const auto& [name, v] : x.rules.source.get("positions")->members)
            if (name.rfind("seat ", 0) == 0) {
              next.get("positions")->erase(name), next.get("boundary")->erase(name);
              break;
            }
        } else next = set_at(next, "/receiving/per round", std::to_string(between(r, 1, 30)));
        if (js::same(next, x.rules.source)) continue;
        bills++;
        const std::string id = "u-" + std::to_string(run) + "-" + std::to_string(k);
        const auto o = ch::step(x, act("cy", "propose", turn, {{"id", id}, {"level", "constitutional"}, {"change.patch", js::dump(js::diff(x.rules.source, next, true))}}));
        if (!o.admitted) {
          breaches += has(o.reason, "formed under");
        } else {
          for (const char* voter : {"cy", "dee"}) ch::step(x, act(voter, "vote", turn, {{"id", id}, {"value", "yes"}}));
          turn += 3;
          if (ch::step(x, act("cy", "amend", turn, {{"id", id}})).admitted) adopted++, extra = static_cast<int>(x.rules.positions.size()) - 4;
        }
        bool all = true;
        for (const auto& q : x.origin.requirements) all = all && fm::holds(q, x.rules.source);
        kept += all;
      }
    }
    s.require("on 20 random runs of bills in a group formed under requirements, the charter in force satisfies every one of them after every bill, and the bills that would "
              "breach one are refused (Proposition 52)",
              bills > 200 && adopted > 100 && breaches > 5 && kept == bills, std::to_string(kept) + " of " + std::to_string(bills) + " kept, " + std::to_string(adopted) + " adopted, " +
                                                                               std::to_string(breaches) + " refused as breaches");
  }
  return s.done();
}
