// Checks of the language of requirements and of formation rules as data (decision 0017): every form of clause read, and what does not
// read refused with a diagnosis; requirements evaluated on the example charter, with the place at which one fails; the star and the
// quantifiers held, on 300 random documents, to the same clause asked plainly of every concrete path (Proposition 48); negation and
// "no" held to their definitions; the part formation read with every clause, its faults named, and each rule read as a production.

#include <thesmos/formation/formation.hpp>

#include <calx/random/stream.hpp>
#include <calx/verification/check.hpp>
#include <symploke/jsonld/json.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace thesmos;
namespace fm = thesmos::formation;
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
long long between(calx::random::Stream& r, long long lo, long long hi) { return lo + static_cast<long long>(r.below(static_cast<std::uint64_t>(hi - lo + 1))); }
bool holds(const std::string& requirement, const Json& doc) { return fm::holds(fm::read_requirement(requirement), doc); }

// A random document: objects and lists three deep over a few names, with scalars at the leaves.
Json random_value(calx::random::Stream& r, int depth) {
  static const char* names[] = {"a", "b", "c"};
  static const char* words[] = {"x", "y", "z"};
  const long long form = between(r, 0, depth > 0 ? 5 : 2);
  if (form == 0) return Json::string(words[between(r, 0, 2)]);
  if (form == 1) {
    const long long n = between(r, 0, 4);
    return Json::num(static_cast<double>(n), std::to_string(n));
  }
  if (form == 2) return Json::boolean(between(r, 0, 1) == 1);
  if (form == 3) {
    Json list = Json::array();
    for (long long k = between(r, 0, 3); k > 0; k--) list.items.push_back(random_value(r, depth - 1));
    return list;
  }
  Json object = Json::object();
  for (const char* name : names)
    if (between(r, 0, 2) > 0) object.set(name, random_value(r, depth - 1));
  return object;
}
// Every concrete path that a path with stars stands for on a document: each star replaced by a member's name or an element's place.
void concrete(const Json* at, const std::vector<std::string>& path, std::size_t k, std::string so_far, std::vector<std::string>& out) {
  if (k == path.size()) {
    out.push_back(so_far);
    return;
  }
  auto below = [&](const std::string& name) { return so_far.empty() ? name : so_far + "." + name; };
  if (path[k] == "*") {
    if (!at) return;
    if (at->is_object())
      for (const auto& [name, v] : at->members) concrete(&v, path, k + 1, below(name), out);
    else if (at->is_array())
      for (std::size_t i = 0; i < at->items.size(); i++) concrete(&at->items[i], path, k + 1, below(std::to_string(i)), out);
    return;
  }
  const Json* next = nullptr;
  if (at && at->is_object()) next = at->get(path[k]);
  else if (at && at->is_array() && path[k].find_first_not_of("0123456789") == std::string::npos && std::stoull(path[k]) < at->items.size()) next = &at->items[std::stoull(path[k])];
  concrete(next, path, k + 1, below(path[k]), out);
}
}  // namespace

int main() {
  calx::verification::Suite s;
  const Json workshop = js::parse(slurp(std::string(THESMOS_DATA) + "/examples/workshop.json"));

  // ---- 1. Reading ----
  {
    const fm::Requirement r = fm::read_requirement("every aggregation.*.count-by is one of 'provider', 'origin', 'person' and not formation is present and positions at most 12");
    using Q = fm::Clause::Quantifier;
    using Op = fm::Clause::Op;
    const bool read = r.ok() && r.clauses.size() == 3 && r.clauses[0].quantifier == Q::every && r.clauses[0].path == std::vector<std::string>{"aggregation", "*", "count by"} &&
                      r.clauses[0].star == std::vector<bool>{false, true, false} && r.clauses[0].op == Op::one_of && r.clauses[0].values == std::vector<std::string>{"provider", "origin", "person"} &&
                      r.clauses[1].negated && r.clauses[1].op == Op::present && r.clauses[1].quantifier == Q::plain && r.clauses[2].op == Op::at_most && r.clauses[2].number == 12;
    const fm::Requirement quoted = fm::read_requirement("aggregation.'amend constitutional'.rule is 'two thirds' and some x.'*'.y contains 'z' and no a.b above 3");
    const bool exact = quoted.ok() && quoted.clauses[0].path == std::vector<std::string>{"aggregation", "amend constitutional", "rule"} && quoted.clauses[1].path[1] == "*" &&
                       !quoted.clauses[1].star[1] && quoted.clauses[1].quantifier == Q::some && quoted.clauses[2].quantifier == Q::none && quoted.clauses[2].op == Op::above;
    s.require("a requirement is read clause by clause: its quantifier, its path with hyphens read as spaces, the star told from a member named by a star, its test and its values",
              read && exact, r.error + quoted.error);
    std::size_t refused = 0, diagnosed = 0;
    const std::vector<std::string> wrong = {"", "positions", "positions is", "positions are present", "positions at least many", "Positions is present",
                                            "positions is present and", "some a.b", "a..b is present", "a is 'unclosed", "a at least 9999999999999999999999"};
    for (const auto& text : wrong) {
      const fm::Requirement q = fm::read_requirement(text);
      refused += !q.ok(), diagnosed += !q.error.empty();
    }
    s.require("what is no requirement is refused with the reader's diagnosis: a path alone, a test unknown, a number that is none or too large, an unclosed value, a capital in a name",
              refused == wrong.size() && diagnosed == wrong.size(), std::to_string(refused) + " of " + std::to_string(wrong.size()));
  }

  // ---- 2. Evaluation on a charter ----
  {
    const std::vector<std::pair<std::string, bool>> cases = {
        {"claims.outsiders is 'true'", true},
        {"every aggregation.*.count-by is one of 'provider', 'origin', 'person'", true},
        {"every aggregation.*.count-by is 'origin'", false},
        {"some aggregation.*.rule is 'two thirds'", true},
        {"no aggregation.*.rule is 'unanimity'", true},
        {"positions at most 12", true},
        {"positions at most 3", false},
        {"positions above 3 and positions below 5", true},
        {"not formation is present", true},
        {"formation is present", false},
        {"amendment.entrenched contains 'claims'", true},
        {"amendment.entrenched contains 'purpose'", false},
        {"positions contains 'steward'", true},
        {"some bodies.*.of contains 'steward'", true},
        {"every bodies.*.of contains 'steward'", true},
        {"every bodies.*.of contains 'member'", false},
        {"no positions.*.held-by contains 'group'", true},
        {"every positions.*.held-by is present", true},
        {"every positions.*.term is present", false},
        {"some positions.*.term is present", false},
        {"aggregation.'amend constitutional'.rule is 'two thirds'", true},
        {"aggregation.amend-constitutional.rule is 'two thirds'", true},
        {"receiving.per-round at least 6", true},
        {"receiving.per-round above 6", false},
        {"receiving.per-round is '6'", true},
        {"choice.0.who is 'anyone'", true},
        {"choice.99.who is present", false},
        {"boundary.steward.exit.notice is 'one round'", true},
        {"purpose is present and name is 'workshop'", true},
        {"every boundary.*.exit is 'free'", false},
        {"external.card is 'true' and external.envoys at most 0", true},
    };
    std::size_t right = 0;
    std::string first;
    for (const auto& [text, expected] : cases) {
      const fm::Requirement q = fm::read_requirement(text);
      const bool ok = q.ok() && fm::holds(q, workshop) == expected;
      right += ok;
      if (!ok && first.empty()) first = text + (q.ok() ? "" : ": " + q.error);
    }
    s.require("requirements are true or false of the example charter as its text says: members, lists, counts, numbers, booleans, a member that some objects lack, a place in a list",
              right == cases.size(), std::to_string(right) + " of " + std::to_string(cases.size()) + (first.empty() ? "" : "; first wrong: " + first));
    const fm::Requirement every = fm::read_requirement("every boundary.*.exit is 'free'");
    const fm::Failure f = fm::failure(every, workshop);
    const std::string why = fm::why(fm::read_requirement("positions at most 3 and claims.outsiders is 'true'"), workshop);
    s.require("a requirement that fails says where: the place a quantified clause fails at, and the clause among several",
              f.failed && f.place == "boundary.steward.exit" && has(why, "positions at most 3") && has(why, "fails in") && fm::why(every, js::parse(R"({"boundary": {}})")).empty(), f.place + " | " + why);
  }

  // ---- 3. The star and the quantifiers (Proposition 48) ----
  {
    calx::random::Stream r(20261202, 48, 0, 0);
    static const char* segments[] = {"a", "b", "c", "*", "0", "1"};
    static const char* tests[] = {"is present", "is 'x'", "is one of 'x', '1', 'true'", "contains 'y'", "contains 'a'", "at least 2", "at most 1", "above 0", "below 3"};
    std::size_t cases = 0, agree = 0, with_stars = 0, nonempty = 0;
    std::string first;
    for (int run = 0; run < 300; run++) {
      Json doc = Json::object();
      for (const char* name : {"a", "b", "c"}) doc.set(name, random_value(r, 3));
      for (int k = 0; k < 12; k++) {
        std::vector<std::string> path;
        std::string written;
        for (long long n = between(r, 1, 4); n > 0; n--) {
          path.push_back(segments[between(r, 0, 5)]);
          written += (written.empty() ? "" : ".") + path.back();
        }
        const std::string test = tests[between(r, 0, 8)];
        std::vector<std::string> paths;
        concrete(&doc, path, 0, {}, paths);
        bool all = true, any = false;
        for (const auto& p : paths) {
          const bool one = holds(p + " " + test, doc);
          all = all && one, any = any || one;
        }
        const bool every = holds("every " + written + " " + test, doc), some = holds("some " + written + " " + test, doc), none = holds("no " + written + " " + test, doc);
        const bool plain = holds(written + " " + test, doc), negated = holds("not " + written + " " + test, doc), not_some = holds("not some " + written + " " + test, doc);
        const bool ok = every == all && some == any && none == !any && plain == (all && !paths.empty()) && negated == !plain && not_some == none;
        cases++, agree += ok, with_stars += written.find('*') != std::string::npos, nonempty += !paths.empty();
        if (!ok && first.empty()) first = written + " " + test + " on " + js::dump(doc);
      }
    }
    s.require("on 300 random documents and 3,600 clauses, \"every\" holds exactly when the clause asked plainly holds of every concrete path the stars stand for, \"some\" when it holds "
              "of one, \"no\" when of none; a plain clause holds when it selects something and all of it passes; negation negates (Proposition 48)",
              cases == 3600 && agree == cases && with_stars > 1000 && nonempty > 1500, std::to_string(agree) + " of " + std::to_string(cases) + (first.empty() ? "" : "; first: " + first));
  }

  // ---- 4. Formation rules as data ----
  {
    const Json part = js::parse(R"({
      "registrar": "steward", "review": "assembly", "term": 3, "silence": "review",
      "kinds": {
        "working group": {"founders": {"who": "any position", "at least": 2}, "members": {"person": {"at least": 1}, "operative": {"at most": 20}, "all": {"at most": 30}},
                          "by": "rule", "requires": ["claims.outsiders is 'true'", "not formation is present"], "limit": 12, "term": 40, "binding": "descendants",
                          "note": "A group formed for one task."},
        "guild": {"founders": ["steward", "reviewer"], "by": "office", "binding": false},
        "league": {"founders": "anyone", "members": {"group": {"at least": 2}}, "by": {"decision": "charter a league"}},
        "chapter": {"by": {"office": "reviewer"}}
      }})");
    const fm::Rules rules = fm::read(&part);
    const auto& wg = rules.kinds.at("working group");
    const auto& guild = rules.kinds.at("guild");
    const auto& league = rules.kinds.at("league");
    const auto& chapter = rules.kinds.at("chapter");
    const bool read = rules.declared && rules.unread.empty() && rules.registrar == "steward" && rules.review == "assembly" && rules.term == "3" && rules.silence == "review" &&
                      rules.kinds.size() == 4 && wg.any_position && wg.founders_least == 2 && wg.members_declared && wg.members.at(kernel::Kind::person).least == 1 &&
                      wg.members.at(kernel::Kind::operative).greatest == 20 && wg.members_all.greatest == 30 && wg.by == "rule" && wg.asks.size() == 2 && wg.asks[0].ok() && wg.limit == 12 &&
                      wg.term == 40 && wg.binding == "descendants" && !wg.note.empty() && guild.founders == std::vector<std::string>{"steward", "reviewer"} && guild.by == "office" &&
                      guild.office.empty() && guild.binding == "formation" && league.anyone && league.by == "decision" && league.decision == "charter a league" &&
                      league.members.at(kernel::Kind::community).least == 2 && chapter.by == "office" && chapter.office == "reviewer" && chapter.any_position && chapter.binding == "amendments";
    s.require("the part formation is read with every clause: the registrar, the review body, the term and the rule of silence; for each kind its founders, its members with their "
              "bounds, how it is decided, what it requires, its limit, its term and how far its requirements bind",
              read, rules.unread.empty() ? "" : rules.unread.front());
    s.require("each formation rule reads as a production of the formation grammar: the kind, and each kind of party among its members with its bounds",
              fm::production(wg) == "working group -> person{1,*} operative{0,20}" && fm::production(league) == "league -> group{2,*}" && fm::production(guild) == "guild -> any",
              fm::production(wg) + " | " + fm::production(league) + " | " + fm::production(guild));
    const Json bad = js::parse(R"({"silence": "tacit", "registrar": 3, "voice": "x",
      "kinds": {"a": {"founders": {"who": 3, "at least": 0}, "members": {"robot": 1, "person": {"at least": 3, "at most": 2}}, "by": "lot", "requires": ["positions are few", 4],
                      "limit": 0, "binding": "forever", "colour": "red"}, "": {}}})");
    const fm::Rules wrong = fm::read(&bad);
    std::size_t named = 0;
    for (const char* part_of : {"silence past the term", "names its registrar as a text", "no clause \"voice\"", "who may found", "no whole number of one or more", "\"robot\", which is no kind of party",
                                "at least 3 and at most 2", "is decided \"by\" rule", "which does not read", "each requirement as a text", "declares a limit", "binds \"formation\"",
                                "no clause \"colour\"", "a kind of group has a name"}) {
      bool found = false;
      for (const auto& u : wrong.unread) found = found || has(u, part_of);
      named += found;
    }
    s.require("what a part formation writes amiss is named, clause by clause, and nothing of it is guessed at", named == 14 && fm::read(nullptr).declared == false && !fm::read(nullptr).kinds.size(),
              std::to_string(named) + " of 14 among " + std::to_string(wrong.unread.size()));
  }
  return s.done();
}
