// Checks of a group's delegates across records (decision 0019): a group that is a party of its own record mandates two envoys in its
// own name by its steward's hand; each mandate's passport is issued from the group's record and holds from the document, the act that
// issued it being of the group's own record though its author is the office's holder; the same document under another home is
// refused; the envoys present their passports at a league in which the group holds a seat, vote under their mandates, and their two
// votes count once, for the group that answers for them.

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
Json set_at(Json doc, const std::string& pointer, const std::string& value) {
  const js::Patched p = js::patch(doc, js::parse(R"([{"op": "add", "path": ")" + pointer + R"(", "value": )" + value + "}]"));
  return p.ok ? p.value : doc;
}
// The atelier: a group whose steward may mandate delegates in its name, a party of its own record with its two envoys.
State atelier() {
  State s(Parties{}, constitutions::read(set_at(workshop(), "/choice/-", R"({"who": "steward", "may": ["delegate"]})")));
  Act f = act("sam", "found", 0,
              {{"community", "atelier"},
               {"parties", R"([{"id": "sam", "kind": "person"}, {"id": "atelier", "kind": "group"},
                               {"id": "atelier/envoy-1", "kind": "operative", "controller": "atelier", "provider": "provider-a"},
                               {"id": "atelier/envoy-2", "kind": "operative", "controller": "atelier", "provider": "provider-a"}])"}});
  f.holders = {{"sam", "steward"}};
  ch::step(s, f);
  for (const char* n : {"1", "2"}) {
    Mandate m;
    m.id = std::string("m-envoy-") + n, m.principal = "atelier", m.holder = std::string("atelier/envoy-") + n;
    m.kinds = {"present", "vote", "say"};
    m.from = 0, m.to = 100000;
    m.communities = {"league"};
    m.credential = archeion::fixity::sha256_hex(std::string("token ") + n);
    Act a = act("sam", "mandate", 1);
    a.grant = m;
    ch::step(s, a);
  }
  return s;
}
// The league: its members are groups, it accepts passports the atelier issues, and its operational amendments are counted by origin.
State league() {
  Json doc = workshop();
  doc.set("name", Json::string("league"));
  doc = set_at(doc, "/positions/member/held by", R"(["group"])");
  doc = set_at(doc, "/aggregation/amend operational/count by", R"("origin")");
  doc = set_at(doc, "/aggregation/amend operational/tempo", R"("operative")");
  doc.set("passports", js::parse(R"({"accepted from": ["atelier"], "require": ["provider"], "status by": "steward"})"));
  State s(Parties{}, constitutions::read(doc));
  Act f = act("lea", "found", 0, {{"community", "league"}, {"parties", R"([{"id": "lea", "kind": "person"}, {"id": "atelier", "kind": "group"}])"}});
  f.holders = {{"lea", "steward"}};
  ch::step(s, f);
  return s;
}
}  // namespace

int main() {
  calx::verification::Suite s;
  const State home = atelier();
  const auto one = x::issue("atelier", home, "m-envoy-1", {}, {"model-7", "the first envoy", {}, {}});
  const auto two = x::issue("atelier", home, "m-envoy-2", {}, {"model-7", "the second envoy", {}, {}});
  const x::Head head = x::head("atelier", home);
  {
    x::Trust trust;
    trust.homes = {head};
    const auto holds = one.admitted ? x::verify(one.passport, trust, {{}, "league", {}}) : apodeixis::kernel::Verdict::no("issued", one.reason);
    x::Passport elsewhere = one.passport;
    elsewhere.home = "another group";
    const auto forged = one.admitted ? x::verify(elsewhere, trust, {{}, "league", {}}) : holds;
    s.require("a group's mandate to its envoy is an act of the group's own record, made by its steward's hand: the passport issued from that record holds from the document "
              "alone, and the same chain shown as another home's is refused, its act being made by no principal",
              home.mandates.count("m-envoy-1") && one.admitted && two.admitted && one.passport.principal.id == "atelier" && one.passport.principal.kind == Kind::community &&
                  one.passport.chain.front().act.author == "sam" && holds.holds() && !forged.holds() && has(forged.reason, "not made by its principal"),
              one.reason + " | " + holds.reason + " | " + forged.reason);
  }
  if (!one.admitted || !two.admitted) return s.done();

  State host = league();
  ch::step(host, act("lea", "report", 1, {{"head of", head.community}, {"size", std::to_string(head.size)}, {"root", archeion::fixity::hex(head.root)}}));
  const auto seated = ch::step(host, act("lea", "admit", 1, {{"position", "member"}, {"whom", "atelier"}}));
  const auto first = ch::step(host, act("atelier/envoy-1", "present", 2, {{"passport", x::write(one.passport)}}, "m-envoy-1"));
  const auto second = ch::step(host, act("atelier/envoy-2", "present", 2, {{"passport", x::write(two.passport)}}, "m-envoy-2"));
  ch::step(host, act("lea", "propose", 3, {{"id", "p-1"}, {"level", "operational"}, {"change.receiving", "9"}}));
  const auto vote_one = ch::step(host, act("atelier/envoy-1", "vote", 3, {{"id", "p-1"}, {"value", "yes"}}, "m-envoy-1"));
  const auto vote_two = ch::step(host, act("atelier/envoy-2", "vote", 3, {{"id", "p-1"}, {"value", "yes"}}, "m-envoy-2"));
  ch::step(host, act("lea", "vote", 3, {{"id", "p-1"}, {"value", "no"}}));
  const auto& p = host.proposals.at("p-1");
  const auto tally = procedures::decide(host.parties, p.ballots(), procedures::Unit::origin, *procedures::read_rule("majority"));
  const auto tied = ch::step(host, act("lea", "amend", 3, {{"id", "p-1"}}));
  s.require("the group holds a seat in the league and its envoys present their passports there; each votes under its mandate as a member's delegate, the group answering; "
            "counted by origin their two votes are one, so that one for and one against is no majority",
            seated.admitted && host.holds("atelier", "member") && first.admitted && second.admitted && vote_one.admitted && vote_two.admitted && p.bearers.at("atelier/envoy-1") == "atelier" &&
                p.bearers.at("atelier/envoy-2") == "atelier" && tally.count.favour == procedures::Rational(1) && tally.count.total == procedures::Rational(2) && !tied.admitted &&
                has(tied.reason, "has not passed"),
            seated.reason + " | " + first.reason + " | " + second.reason + " | " + vote_one.reason + " | " + tally.count.favour.str() + "/" + tally.count.total.str() + " | " + tied.reason);
  return s.done();
}
