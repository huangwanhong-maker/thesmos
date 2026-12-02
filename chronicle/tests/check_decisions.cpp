// Checks of abstention, quorum, decisions attested by an office, and mandates issued in a group's name (decision 0019): a quorum read
// as an exact share and a decision declared attested, with their faults; an abstention counted toward the quorum and in no share; a
// proposal that has passed and lacks its quorum not decided, counted in the decision's own unit; on 200 random votes, a proposal
// decidable exactly when it passes its rule on the ballots cast for or against and the turnout meets the quorum (Proposition 55);
// ballots of any form kept as written, the proposal decided only once the office attests its outcome, by no party to it, and closed
// when attested failed; a mandate in the group's name issued only by an office empowered to delegate, as a root, for a group that
// is a party of its own record.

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
namespace js = symploke::jsonld;
using Json = symploke::jsonld::Json;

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
// The example charter with a quorum on its operational amendments, a decision whose outcome the reviewer attests, and a steward who
// may mandate delegates in the group's name.
Json hall(const std::string& quorum = "1/2", const std::string& count_by = "person") {
  Json doc = workshop();
  doc = set_at(doc, "/aggregation/amend operational", R"({"body": "assembly", "rule": "majority", "count by": ")" + count_by + R"(", "tempo": "operative", "quorum": ")" + quorum + R"("})");
  doc = set_at(doc, "/aggregation/choose", R"({"body": "assembly", "rule": "attested", "attested by": "reviewer", "method": "instant runoff", "count by": "person", "tempo": "operative"})");
  doc = set_at(doc, "/choice/-", R"({"who": "steward", "may": ["delegate"]})");
  return doc;
}
State founded(const Json& doc, bool group_declared = true) {
  Parties ps;
  for (const char* p : {"sam", "rae", "cy", "dee", "eve", "fay"}) ps.add({p, Kind::person});
  ps.add({"cy/one", Kind::operative, "cy", "a provider"});
  ps.add({"cy/two", Kind::operative, "cy", "a provider"});
  ps.add({"workshop/envoy", Kind::operative, "workshop", "a provider"});
  if (group_declared) ps.add({"workshop", Kind::community});
  State s(ps, constitutions::read(doc));
  Act f = act("sam", "found", 0);
  f.holders = {{"sam", "steward"}, {"rae", "reviewer"}};
  ch::step(s, f);
  for (const char* p : {"cy", "dee"}) ch::step(s, act(p, "join", 1, {{"position", "contributor"}}));
  return s;
}
}  // namespace

int main() {
  calx::verification::Suite s;

  // ---- 1. The quorum and the attested decision in a charter ----
  {
    const auto c = constitutions::read(hall());
    const auto faults = constitutions::admission(c);
    Json bad = hall();
    bad = set_at(bad, "/aggregation/admit/quorum", R"("3/2")");
    bad = set_at(bad, "/aggregation/answer claim/quorum", R"("half")");
    bad = set_at(bad, "/aggregation/appoint steward/attested by", R"("reviewer")");
    bad = set_at(bad, "/aggregation/choose/attested by", R"("herald")");
    bad = set_at(bad, "/aggregation/sortition", R"({"body": "assembly", "rule": "attested", "count by": "person", "tempo": "operative"})");
    std::size_t named = 0;
    for (const auto& f : constitutions::admission(constitutions::read(bad)))
      for (const char* part : {"the quorum of admit is no share", "answer claim declares a quorum that is no whole number", "the decision appoint steward is attested", "herald, an office the constitution lacks",
                               "the decision sortition is attested"})
        named += f.condition == 2 && has(f.reason, part);
    s.require("a decision declares a quorum as an exact share above nought and at most one, and may be declared attested: its rule written \"attested\" and the office that attests "
              "it named, both or neither, the office one the charter has",
              faults.empty() && c.aggregation.at("amend operational").has_quorum && c.aggregation.at("amend operational").quorum == procedures::Rational(1) / procedures::Rational(2) &&
                  c.aggregation.at("choose").attested_by == "reviewer" && c.aggregation.at("choose").method == "instant runoff" && named == 5,
              (faults.empty() ? std::string() : faults.front().reason) + " named " + std::to_string(named));
  }

  // ---- 2. Abstention and quorum ----
  {
    State st = founded(hall());
    ch::step(st, act("sam", "propose", 2, {{"id", "p-1"}, {"level", "operational"}, {"change.receiving", "9"}}));
    ch::step(st, act("sam", "vote", 2, {{"id", "p-1"}, {"value", "yes"}}));
    const auto alone = ch::step(st, act("sam", "amend", 2, {{"id", "p-1"}}));
    ch::step(st, act("rae", "vote", 2, {{"id", "p-1"}, {"value", "abstain"}}));
    const auto bill = ch::profile(st).bills;
    const auto with_abstention = ch::step(st, act("sam", "amend", 2, {{"id", "p-1"}}));
    s.require("a proposal that has passed on the ballots cast is not decided while fewer than the quorum have voted; an abstention counts toward the quorum and in no share, and "
              "the proposal is then adopted; the profile shows the turnout, the quorum and the abstentions",
              !alone.admitted && has(alone.reason, "no quorum: 1 of 4") && bill.size() == 1 && bill[0].abstained == 1 && bill[0].present == "2" && bill[0].members == "4" && bill[0].quorum == "1/2" &&
                  bill[0].favour == "1" && bill[0].total == "1" && with_abstention.admitted && st.rules.receiving_per_round == 9,
              alone.reason + " | " + with_abstention.reason);
    ch::step(st, act("sam", "propose", 3, {{"id", "p-2"}, {"level", "operational"}, {"change.receiving", "7"}}));
    ch::step(st, act("sam", "vote", 3, {{"id", "p-2"}, {"value", "yes"}}));
    ch::step(st, act("rae", "vote", 3, {{"id", "p-2"}, {"value", "abstain"}}));
    ch::step(st, act("rae", "vote", 3, {{"id", "p-2"}, {"value", "no"}}));
    const auto tied = ch::step(st, act("sam", "amend", 3, {{"id", "p-2"}}));
    s.require("a member that abstained and then votes against is counted in the share: one for and one against is no majority", !tied.admitted && has(tied.reason, "has not passed") &&
                                                                                                                                st.proposals.at("p-2").abstained.empty(),
              tied.reason);
    // Counted by origin, two agents of one person are one unit of the turnout.
    State by_origin = founded(hall("1/2", "origin"));
    for (const char* agent : {"cy/one", "cy/two"}) {
      Act m = act("cy", "mandate", 2);
      m.grant = Mandate{std::string("m-") + agent, "cy", agent, {"join", "vote"}, {}, {}, 0, 1000};
      ch::step(by_origin, m);
      ch::step(by_origin, act(agent, "join", 2, {{"position", "contributor"}}, std::string("m-") + agent));
    }
    ch::step(by_origin, act("sam", "propose", 3, {{"id", "p-3"}, {"level", "operational"}, {"change.receiving", "8"}}));
    for (const char* agent : {"cy/one", "cy/two"}) ch::step(by_origin, act(agent, "vote", 3, {{"id", "p-3"}, {"value", "yes"}}, std::string("m-") + agent));
    const auto one_origin = ch::step(by_origin, act("sam", "amend", 3, {{"id", "p-3"}}));
    ch::step(by_origin, act("dee", "vote", 3, {{"id", "p-3"}, {"value", "abstain"}}));
    const auto two_origins = ch::step(by_origin, act("sam", "amend", 3, {{"id", "p-3"}}));
    s.require("the quorum is counted in the decision's own unit: two agents of one person are one origin of four, short of a half, and a second origin's abstention meets it",
              !one_origin.admitted && has(one_origin.reason, "no quorum: 1 of 4") && two_origins.admitted, one_origin.reason + " | " + two_origins.reason);
  }

  // ---- 3. Random votes (Proposition 55) ----
  {
    calx::random::Stream r(20261202, 55, 0, 0);
    const std::vector<std::string> members = {"sam", "rae", "cy", "dee"};
    std::size_t runs = 200, agree = 0, decided = 0, short_of_quorum = 0;
    for (std::size_t run = 0; run < runs; run++) {
      const long long numerator = between(r, 1, 4);
      State st = founded(hall(std::to_string(numerator) + "/4"));
      ch::step(st, act("sam", "propose", 2, {{"id", "p"}, {"level", "operational"}, {"change.receiving", "9"}}));
      long long yes = 0, no = 0, abstain = 0;
      for (const auto& m : members) {
        const long long v = between(r, 0, 3);
        if (v == 3) continue;
        ch::step(st, act(m, "vote", 2, {{"id", "p"}, {"value", v == 0 ? "yes" : v == 1 ? "no" : "abstain"}}));
        (v == 0 ? yes : v == 1 ? no : abstain)++;
      }
      const bool expected = yes > no && (yes + no + abstain) * 4 >= numerator * 4;
      const auto o = ch::step(st, act("sam", "amend", 2, {{"id", "p"}}));
      agree += o.admitted == expected, decided += o.admitted, short_of_quorum += !o.admitted && has(o.reason, "no quorum");
    }
    s.require("on 200 random votes of four members under a random quorum, a proposal is adopted exactly when more voted for than against and those who voted or abstained are "
              "the quorum's share of the members (Proposition 55)",
              agree == runs && decided > 30 && short_of_quorum > 10, std::to_string(agree) + " of " + std::to_string(runs) + "; " + std::to_string(decided) + " adopted, " +
                                                                      std::to_string(short_of_quorum) + " short of the quorum");
  }

  // ---- 4. A decision attested by an office ----
  {
    Json doc = hall();
    doc.get("amendment")->set("operational", Json::string("choose"));
    State st = founded(doc);
    ch::step(st, act("sam", "propose", 2, {{"id", "c-1"}, {"level", "operational"}, {"title", "The receiving capacity"}, {"change.receiving", "12"}}));
    const auto ballot = ch::step(st, act("cy", "vote", 2, {{"id", "c-1"}, {"value", "12 > 9 > 6"}}));
    ch::step(st, act("dee", "vote", 2, {{"id", "c-1"}, {"value", "9 > 12 > 6"}}));
    ch::step(st, act("sam", "vote", 2, {{"id", "c-1"}, {"value", "12 > 6 > 9"}}));
    const auto unattested = ch::step(st, act("sam", "amend", 2, {{"id", "c-1"}}));
    const std::string asked = [&] {
      for (const auto& w : ch::brief(st, "rae").work)
        if (w.kind == "attest" && w.id == "c-1") return w.what;
      return std::string();
    }();
    const auto by_other = ch::step(st, act("cy", "attest", 2, {{"proposal", "c-1"}, {"outcome", "passed"}, {"tally", "12: 2, 9: 1"}}));
    const auto no_tally = ch::step(st, act("rae", "attest", 2, {{"proposal", "c-1"}, {"outcome", "passed"}}));
    const auto no_outcome = ch::step(st, act("rae", "attest", 2, {{"proposal", "c-1"}, {"outcome", "likely"}, {"tally", "x"}}));
    const auto attested = ch::step(st, act("rae", "attest", 2, {{"proposal", "c-1"}, {"outcome", "passed"}, {"tally", "first round: 12 has 2 of 3"}}));
    const auto bill = ch::profile(st).bills;
    const auto adopted = ch::step(st, act("sam", "amend", 2, {{"id", "c-1"}}));
    s.require("under a decision attested by an office the ballots are kept as written and counted by no rule of the kernel: the proposal is not decided until the office attests "
              "its outcome with a tally; no one outside the office attests; the briefing asks the office's holder; the adoption then stands, and the statute book keeps the "
              "attested outcome and tally",
              ballot.admitted && st.proposals.at("c-1").cast.at("cy") == "12 > 9 > 6" && st.proposals.at("c-1").votes.empty() && !unattested.admitted && has(unattested.reason, "awaits its attestation") &&
                  has(asked, "by the method instant runoff: 3 ballots are cast") && !by_other.admitted && has(by_other.reason, "the office reviewer") && !no_tally.admitted && !no_outcome.admitted &&
                  attested.admitted && bill.size() == 1 && bill[0].attested == "passed" && bill[0].cast == 3 && bill[0].passing && bill[0].method == "instant runoff" && adopted.admitted &&
                  st.rules.receiving_per_round == 12 && st.enactments.back().favour == "passed" && st.enactments.back().total == "first round: 12 has 2 of 3" && st.enactments.back().counted == 3,
              unattested.reason + " | " + asked + " | " + by_other.reason + " | " + no_tally.reason + " | " + attested.reason + " | " + adopted.reason);
    ch::step(st, act("rae", "propose", 3, {{"id", "c-2"}, {"level", "operational"}, {"change.receiving", "3"}}));
    const auto own = ch::step(st, act("rae", "attest", 3, {{"proposal", "c-2"}, {"outcome", "passed"}, {"tally", "by acclaim"}}));
    ch::step(st, act("sam", "propose", 3, {{"id", "c-3"}, {"level", "operational"}, {"change.receiving", "4"}}));
    const auto failed = ch::step(st, act("rae", "attest", 3, {{"proposal", "c-3"}, {"outcome", "failed"}, {"tally", "no ballot for it"}}));
    const auto after = ch::step(st, act("sam", "amend", 3, {{"id", "c-3"}}));
    const auto elsewhere = ch::step(st, act("rae", "attest", 3, {{"proposal", "c-9"}, {"outcome", "passed"}, {"tally", "x"}}));
    State plain = founded(hall());
    ch::step(plain, act("sam", "propose", 2, {{"id", "p-1"}, {"level", "operational"}, {"change.receiving", "9"}}));
    const auto counted = ch::step(plain, act("rae", "attest", 2, {{"proposal", "p-1"}, {"outcome", "passed"}, {"tally", "x"}}));
    s.require("the office's holder attests no outcome of a proposal of its own; an outcome attested failed closes the proposal; a decision counted by its rule is attested by no "
              "one",
              !own.admitted && has(own.reason, "a party to the proposal") && failed.admitted && st.proposals.at("c-3").status == "failed" && !after.admitted && !elsewhere.admitted &&
                  !counted.admitted && has(counted.reason, "counted by its rule"),
              own.reason + " | " + after.reason + " | " + counted.reason);
  }

  // ---- 5. A mandate in the group's name ----
  {
    State st = founded(hall());
    Mandate m;
    m.id = "m-envoy", m.principal = "workshop", m.holder = "workshop/envoy";
    m.kinds = {"present", "vote", "say"};
    m.from = 0, m.to = 1000;
    m.communities = {"a league"};
    m.credential = archeion::fixity::sha256_hex("the envoy's token");
    Act by_steward = act("sam", "mandate", 2), by_reviewer = act("rae", "mandate", 2);
    by_steward.grant = m, by_reviewer.grant = m;
    const auto unempowered = ch::step(st, by_reviewer);
    Mandate under = m;
    under.id = "m-under", under.parent = "m-other";
    Act not_root = act("sam", "mandate", 2);
    not_root.grant = under;
    const auto child = ch::step(st, not_root);
    const auto issued = ch::step(st, by_steward);
    const bool stands = issued.admitted && st.mandates.count("m-envoy") && mandates::root_principal(st.mandates, "m-envoy") == "workshop" &&
                        mandates::faults(st.parties, st.mandates, "m-envoy", st.revoked).empty();
    const auto speaks = ch::step(st, act("workshop/envoy", "say", 3, {}, "m-envoy"));
    State undeclared = founded(hall(), false);
    const auto no_party = ch::step(undeclared, by_steward);
    s.require("a group mandates its delegates in its own name by the hand of an office its choice rules empower to delegate: the mandate is a root whose principal is the group, "
              "which answers for what its delegate does; no other office issues it, it is issued under no other mandate, and a group that is no party of its own record issues none",
              !unempowered.admitted && has(unempowered.reason, "empower to delegate") && !child.admitted && has(child.reason, "a root mandate") && stands && speaks.admitted &&
                  ch::bearer(st, st.acts.back()) == "workshop" && !no_party.admitted && has(no_party.reason, "no party of its own record"),
              unempowered.reason + " | " + child.reason + " | " + issued.reason + " | " + speaks.reason + " | " + no_party.reason);
  }
  return s.done();
}
