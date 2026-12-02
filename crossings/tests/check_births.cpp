// Checks of the birth of a group formed within another, across the two records (decision 0017): an agent of one home enters a group
// with its passport, petitions under a mandate that covers the kind found, and the group formed is founded in a record of its own from
// its certificate, from an empty registry; the founding verified against the upstream record (Proposition 49), and refused its verdict
// when the upstream record never admitted it, when the founding declares a head the upstream record does not know, or when the
// certificate is another's; the upstream record growing after the admission changes nothing; the agent shows the same passport in the
// new group, whose mandate names every group formed within the upstream one, verified against the heads the founding declared and
// accepted as the new group's charter says of its upstream; a mandate that names the upstream group alone is refused there, and so is
// any passport where the founding declared no head; a passport issued after the birth and witnessed by the group the new group was formed
// within is accepted once that group's head is reported, and the witness of a group outside the upstream chain is not.
// Where a charter says that upstream also reports for its office of status, the group it was formed within reports heads and parties.

#include <thesmos/crossings/crossings.hpp>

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
namespace x = thesmos::crossings;
namespace ch = thesmos::chronicle;
namespace js = symploke::jsonld;
using Json = symploke::jsonld::Json;

namespace {
std::string slurp(const std::string& path) {
  std::ifstream in(path);
  std::stringstream s;
  s << in.rdbuf();
  return s.str();
}
bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }
Act act(std::string author, std::string kind, long long turn, std::map<std::string, std::string> fields = {}, std::string mandate = {}) {
  Act a;
  a.author = std::move(author), a.kind = std::move(kind), a.turn = turn, a.fields = std::move(fields), a.mandate = std::move(mandate);
  return a;
}
Json workshop() { return js::parse(slurp(std::string(THESMOS_DATA) + "/examples/workshop.json")); }
// The upstream group: the example charter as a host that accepts passports from issuers it recognises, and forms circles by rule,
// asking of each that it accept passports as its upstream did.
Json atelier() {
  Json doc = workshop();
  doc.set("passports", js::parse(R"({"accepted from": "recognised", "require": ["provider"], "status by": "steward"})"));
  doc.get("choice")->items.push_back(js::parse(R"({"who": "steward", "may": ["recognise"]})"));
  doc.set("formation", js::parse(R"({"registrar": "steward", "kinds": {"circle": {"founders": "anyone", "by": "rule", "requires": ["passports.accepted-from is 'upstream'"]}}})"));
  return doc;
}
// The circle's draft charter: the example charter under its name, accepting passports from the issuers its founding declares.
Json circle(const std::string& name) {
  Json doc = workshop();
  doc.set("name", Json::string(name)), doc.set("order", Json::string("circle"));
  doc.set("passports", js::parse(R"({"accepted from": "upstream", "require": ["provider"], "status by": "steward"})"));
  return doc;
}
State host() {
  State s(Parties{}, constitutions::read(atelier()));
  Act f = act("sam", "found", 0, {{"community", "atelier"}, {"parties", R"([{"id": "sam", "kind": "person"}, {"id": "rae", "kind": "person"}])"}});
  f.holders = {{"sam", "steward"}, {"rae", "reviewer"}};
  ch::step(s, f);
  return s;
}
// A home with its person and the agent that person sends, and two mandates: one that may be used in the atelier and in every group
// formed within it, and one that names the atelier alone.
State home() {
  Parties ps;
  ps.add({"ana", Kind::person});
  ps.add({"ana/scribe", Kind::operative, "ana", "provider-a"});
  State s(ps, constitutions::read(workshop()));
  Act f = act("ana", "found", 0, {{"community", "ana-home"}});
  f.holders = {{"ana", "steward"}};
  ch::step(s, f);
  Mandate wide;
  wide.id = "m-scribe", wide.principal = "ana", wide.holder = "ana/scribe";
  wide.kinds = {"present", "say", "request", "attest", "found", "join"};
  wide.from = 0, wide.to = 100000;
  wide.communities = {"atelier", "within:atelier"};
  wide.credential = archeion::fixity::sha256_hex("a token");
  Mandate narrow = wide;
  narrow.id = "m-narrow", narrow.communities = {"atelier"}, narrow.credential = archeion::fixity::sha256_hex("another token");
  for (const Mandate& m : {wide, narrow}) {
    Act a = act("ana", "mandate", 1);
    a.grant = m;
    ch::step(s, a);
  }
  return s;
}
x::Passport passport_of(const State& h, const std::string& id) {
  const auto i = x::issue("ana-home", h, id, {}, {"model-7", "the scribe", {}, {}});
  if (!i.admitted) throw std::runtime_error("no passport: " + i.reason);
  return i.passport;
}
Act presenting(const x::Passport& p, long long turn) { return act(p.holder.id, "present", turn, {{"passport", x::write(p)}}, p.mandate().id); }
std::string heads_of(const State& s, const std::string& community) {
  Json list = Json::array();
  if (const auto it = s.heads.find(community); it != s.heads.end())
    for (const auto& h : it->second) {
      Json j = Json::object();
      j.set("community", Json::string(h.community)), j.set("size", Json::num(static_cast<double>(h.size), std::to_string(h.size))), j.set("root", Json::string(archeion::fixity::hex(h.root)));
      list.items.push_back(std::move(j));
    }
  return js::dump(list);
}
// The founding of a group from its certificate, in a record of its own, from an empty registry.
State born(const Json& charter, const ch::Certificate& cert, const std::string& heads, ch::Outcome* outcome = nullptr) {
  State s(Parties{}, constitutions::read(charter));
  std::map<std::string, std::string> fields = {
      {"community", cert.group},
      {"formed within", cert.within},
      {"certificate", ch::written(cert)},
      {"parties", R"([{"id": "atelier", "kind": "group"}, {"id": "ana", "kind": "person"}, {"id": "ana/scribe", "kind": "operative", "controller": "ana", "provider": "provider-a"}])"}};
  if (!heads.empty()) fields["heads"] = heads;
  Act f = act(cert.within, "found", 0, fields);
  f.holders = cert.holders;
  const auto o = ch::step(s, f);
  if (outcome) *outcome = o;
  return s;
}
}  // namespace

int main() {
  calx::verification::Suite s;
  const State h = home();
  const x::Passport wide = passport_of(h, "m-scribe"), narrow = passport_of(h, "m-narrow");
  const x::Head head = x::head("ana-home", h);

  // ---- 1. An agent enters, petitions and founds ----
  State up = host();
  ch::step(up, act("sam", "report", 1, {{"head of", head.community}, {"size", std::to_string(head.size)}, {"root", archeion::fixity::hex(head.root)}}));
  ch::step(up, act("sam", "recognise", 1, {{"of", "ana-home"}, {"level", "evidence"}}));
  const auto entered = ch::step(up, presenting(wide, 2));
  const Json draft = circle("scribes circle");
  Act petition = act("ana/scribe", "request", 3, {{"type", "formation"}, {"id", "c-1"}, {"kind", "circle"}, {"name", "scribes circle"}, {"charter", js::dump(draft)}}, "m-scribe");
  petition.holders = {{"ana/scribe", "contributor"}, {"ana", "steward"}};
  const auto asked = ch::step(up, petition);
  const auto cert = ch::certificate(up, "scribes circle");
  s.require("an agent that presented its passport petitions under its mandate, which covers the kind found; it speaks for the person who answers for it, and the record forms "
            "the group by rule and issues its certificate",
            entered.admitted && asked.admitted && up.items.at("c-1").status == "admitted" && up.items.at("c-1").bearer == "ana" && cert && cert->within == "atelier" &&
                cert->requirements.size() == 1 && cert->lineage == std::vector<std::string>{"atelier"},
            entered.reason + " | " + asked.reason + " | " + (up.items.count("c-1") ? up.items.at("c-1").finding : std::string()));
  if (!cert) return s.done();

  // ---- 2. The birth, from an empty registry, and its verification across the records ----
  const std::string heads = heads_of(up, "ana-home");
  ch::Outcome birth;
  State circle_state = born(draft, *cert, heads, &birth);
  const auto verified = x::verify_birth(up, circle_state);
  s.require("the group is founded in a record of its own from an empty registry: its founding carries the certificate, declares its parties and the heads it starts by "
            "trusting, and is verified against the upstream record (Proposition 49)",
            birth.admitted && circle_state.community == "scribes circle" && circle_state.origin.formed && circle_state.origin.homes.count("ana-home") && circle_state.heads.count("ana-home") &&
                circle_state.holds("ana/scribe", "contributor") && circle_state.holds("ana", "steward") && circle_state.parties.has("atelier") && verified.holds(),
            birth.reason + " | " + verified.reason);
  {
    State grown = up;
    ch::step(grown, act("sam", "report", 4, {{"formed", "scribes circle"}, {"status", "founded"}}));
    ch::step(grown, act("rae", "say", 5));
    const auto later = x::verify_birth(grown, circle_state);
    const auto never = x::verify_birth(host(), circle_state);
    const std::string forged = R"([{"community": "ana-home", "size": 3, "root": ")" + std::string(64, 'a') + R"("}])";
    ch::Outcome forged_birth;
    const State trusting = born(draft, *cert, forged, &forged_birth);
    const auto unknown_head = x::verify_birth(up, trusting);
    // Another group formed upstream: its certificate does not found this record's charter, and this record is not its birth.
    State two = up;
    Act second = act("ana/scribe", "request", 4, {{"type", "formation"}, {"id", "c-2"}, {"kind", "circle"}, {"name", "second circle"}, {"charter", js::dump(circle("second circle"))}}, "m-scribe");
    second.holders = {{"ana/scribe", "contributor"}, {"ana", "steward"}};
    ch::step(two, second);
    const auto other = ch::certificate(two, "second circle");
    ch::Outcome misfounded;
    if (other) born(draft, *other, heads, &misfounded);
    s.require("the verdict holds as the upstream record grows; it fails where the upstream record never admitted the group, and where the founding declares a head the upstream "
              "record does not know; a founding under another group's certificate is refused by the new record's own fold",
              later.holds() && grown.formed.at("scribes circle").status == "founded" && !never.holds() && has(never.reason, "no group named") && forged_birth.admitted &&
                  !unknown_head.holds() && has(unknown_head.reason, "does not know") && other && !misfounded.admitted,
              later.reason + " | " + never.reason + " | " + unknown_head.reason + " | " + misfounded.reason);
  }

  // ---- 3. The agent in the new group ----
  {
    State st = circle_state;
    const auto too_early = ch::step(st, act("ana/scribe", "say", 1, {}, "m-scribe"));
    const auto shown = ch::step(st, presenting(wide, 1));
    const auto acts_now = ch::step(st, act("ana/scribe", "say", 1, {}, "m-scribe"));
    State other = circle_state;
    const auto named_elsewhere = ch::step(other, presenting(narrow, 1));
    ch::Outcome plain_birth;
    State untrusting = born(draft, *cert, {}, &plain_birth);
    const auto no_head = ch::step(untrusting, presenting(wide, 1));
    s.require("the agent shows in the new group the passport it showed upstream: its mandate names every group formed within the upstream group, the home's head is one the "
              "founding declared, and the charter accepts the issuers its upstream knew; it then acts under its mandate. A mandate that names the upstream group alone is "
              "refused there, and where the founding declared no head no passport can be verified",
              !too_early.admitted && shown.admitted && acts_now.admitted && st.foreign.count("m-scribe") && !named_elsewhere.admitted && has(named_elsewhere.reason, "does not name scribes circle") &&
                  plain_birth.admitted && !no_head.admitted,
              too_early.reason + " | " + shown.reason + " | " + acts_now.reason + " | " + named_elsewhere.reason + " | " + no_head.reason);
  }

  // ---- 4. What the circle is formed under ----
  {
    State st = circle_state;
    Json loosened = st.rules.source;
    loosened.get("passports")->set("accepted from", Json::string("recognised"));
    const auto breach = ch::step(st, act("ana", "propose", 1, {{"id", "open-up"}, {"level", "collective choice"}, {"change.patch", js::dump(js::diff(st.rules.source, loosened, true))}}));
    s.require("the circle may not amend away what it was formed under: a bill that changes from whom it accepts passports is refused, the requirement named",
              !breach.admitted && has(breach.reason, "formed under") && has(breach.reason, "passports.accepted-from"), breach.reason);
  }
  // ---- 5. A passport issued after the birth, witnessed by the group the circle was formed within ----
  {
    // The home issues another mandate after the circle's birth. Its head has moved, so the head the founding declared does not carry
    // the new passport; the atelier witnesses the home's new head.
    State later_home = h;
    Mandate late;
    late.id = "m-late", late.principal = "ana", late.holder = "ana/scribe";
    late.kinds = {"present", "say"};
    late.from = 0, late.to = 100000;
    late.communities = {"within:atelier"};
    late.credential = archeion::fixity::sha256_hex("a third token");
    Act grant = act("ana", "mandate", 2);
    grant.grant = late;
    ch::step(later_home, grant);
    const x::Passport fresh = passport_of(later_home, "m-late");
    const x::Head moved = x::head("ana-home", later_home);
    State notary = up;
    const auto by_upstream = x::witness(notary, "atelier", "rae", 6, moved);
    x::Passport carried = fresh;
    carried.witnesses.push_back(by_upstream.witness);
    // A group outside the circle's upstream chain witnesses the same head.
    State registry(Parties{}, constitutions::read(workshop()));
    Act founding = act("sam", "found", 0, {{"community", "registry"}, {"parties", R"([{"id": "sam", "kind": "person"}, {"id": "rae", "kind": "person"}])"}});
    founding.holders = {{"sam", "steward"}, {"rae", "reviewer"}};
    ch::step(registry, founding);
    const auto by_stranger = x::witness(registry, "registry", "rae", 1, moved);
    x::Passport stranger = fresh;
    stranger.witnesses.push_back(by_stranger.witness);
    auto reporting = [](const x::Head& at) { return act("ana", "report", 1, {{"head of", at.community}, {"size", std::to_string(at.size)}, {"root", archeion::fixity::hex(at.root)}}); };

    State st = circle_state;
    const auto bare = ch::step(st, presenting(fresh, 1));
    const auto unknown = ch::step(st, presenting(carried, 1));
    const auto reported = ch::step(st, reporting(by_upstream.witness.at));
    const auto accepted = ch::step(st, presenting(carried, 1));
    const auto acts_now = ch::step(st, act("ana/scribe", "say", 1, {}, "m-late"));
    State other = circle_state;
    ch::step(other, reporting(by_stranger.witness.at));
    const auto outside = ch::step(other, presenting(stranger, 1));
    s.require("a passport issued after the circle's birth is carried by no head its founding declared; witnessed by the group the circle was formed within, it is accepted once "
              "the circle's office of status has reported that group's head at the witness, with no act of recognition, since the circle exists by that group's word; the "
              "witness of a group outside its upstream chain is not enough",
              by_upstream.admitted && by_stranger.admitted && !bare.admitted && !unknown.admitted && reported.admitted && accepted.admitted && acts_now.admitted &&
                  st.foreign.count("m-late") && !outside.admitted,
              bare.reason + " | " + unknown.reason + " | " + reported.reason + " | " + accepted.reason + " | " + acts_now.reason + " | " + outside.reason);
  }

  // ---- 6. Reports for the office of status from upstream ----
  {
    // A circle whose charter says that upstream also reports: the atelier, which holds no position in it, reports what the circle's
    // own fold cannot see.
    Json relying = circle("relying circle");
    relying.get("passports")->set("status also by", Json::string("upstream"));
    State two = up;
    Act asking = act("ana/scribe", "request", 4, {{"type", "formation"}, {"id", "c-3"}, {"kind", "circle"}, {"name", "relying circle"}, {"charter", js::dump(relying)}}, "m-scribe");
    asking.holders = {{"ana/scribe", "contributor"}, {"ana", "steward"}};
    ch::step(two, asking);
    const auto cert3 = ch::certificate(two, "relying circle");
    ch::Outcome birth3;
    State st = cert3 ? born(relying, *cert3, heads_of(two, "ana-home"), &birth3) : State(Parties{}, constitutions::read(relying));
    const x::Head at = x::head("atelier", two);
    auto reporting = [&](const std::string& author) {
      return act(author, "report", 1, {{"head of", "atelier"}, {"size", std::to_string(at.size)}, {"root", archeion::fixity::hex(at.root)}});
    };
    const auto head_reported = ch::step(st, reporting("atelier"));
    const auto declared = ch::step(st, act("atelier", "report", 1, {{"parties", R"([{"id": "bo", "kind": "person"}, {"id": "registry", "kind": "group"}])"}}));
    const auto outsider = ch::step(st, reporting("registry"));
    // The same report in the circle whose charter does not say so is refused: the atelier holds no position there.
    State plain = circle_state;
    const auto unasked = ch::step(plain, reporting("atelier"));
    const auto undeclared = ch::step(plain, act("atelier", "report", 1, {{"parties", R"([{"id": "bo", "kind": "person"}])"}}));
    // A value other than upstream is a fault of form.
    Json odd = relying;
    odd.get("passports")->set("status also by", Json::string("anyone"));
    bool fault = false;
    for (const auto& f : constitutions::admission(constitutions::read(odd))) fault = fault || has(f.reason, "may also be made from upstream");
    s.require("where a charter says that upstream also reports for its office of status, the group it was formed within reports a head and declares the parties that "
              "arrive, holding no position there, and the reports are read; a group outside the upstream chain reports nothing; where the charter does not say so the "
              "same reports are refused; any other value is a fault of form",
              cert3 && birth3.admitted && head_reported.admitted && st.heads.count("atelier") && declared.admitted && st.parties.has("bo") && st.parties.has("registry") &&
                  !outsider.admitted && !unasked.admitted && !undeclared.admitted && !plain.parties.has("bo") && fault,
              birth3.reason + " | " + head_reported.reason + " | " + declared.reason + " | " + outsider.reason + " | " + unasked.reason + " | " + undeclared.reason);
  }
  return s.done();
}
