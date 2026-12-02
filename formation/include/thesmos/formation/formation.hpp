// The formation of groups within a group: the rules a charter declares for it, and the language of requirements (decision 0017).
//
// Persons and operatives group under norms and form an entity; such entities group in turn, to any depth. A group is formed within one
// upstream group, under that group's formation rules and by its procedure, and is registered there. This header holds what is data:
//
// - A formation rule, one for each kind of group that may be formed within: who may found and how many founders at least; the kinds
//   of party among the first holders, with a least and a greatest number of each; how a petition is decided (by rule, by an office, by
//   a decision of a body); what the draft charter is required to satisfy; the greatest number of standing groups of the kind; the
//   turns after which a group of the kind ends; and how far the requirements bind (the formation alone, the group's later amendments,
//   or also every group formed within it at any depth).
//
// - The language of requirements. A requirement is a statement about a written charter, read by a grammar in BNF on morphe and
//   evaluated on the charter's document:
//
//     requirement ::= clause ( " and " clause )*
//     clause      ::= [ "not " ] ( ( "every " | "some " | "no " ) path " " test | path " " test )
//     test        ::= "is present" | "is " value | "is one of " value ( ", " value )* | "contains " value | op " " number
//     op          ::= "at least" | "at most" | "above" | "below"
//     path        ::= segment ( "." segment )*        segment ::= "*" | name | 'quoted'
//
//   A path selects places of the document from its root. A name selects the member of that name, its hyphens read as spaces
//   ("count-by" is the member "count by"); a quoted segment selects the member written exactly so; a name of digits selects an
//   element of a list by its place; the star selects every member of an object and every element of a list. A member that an object
//   lacks is selected as absent, so that "every positions.*.held-by is present" asks each position for it. A value's text is a
//   string's text, true or false, a whole number in digits; "contains" asks a list for an element of that text, or an object for a
//   member of that name; a comparison reads a number, or counts the elements of a list or the members of an object. A plain clause
//   holds when its path selects something and every place selected passes; "every" holds when every place selected passes, "some"
//   when one does, "no" when none does.
//
//   Examples: claims.outsiders is 'true' · every aggregation.*.count-by is one of 'provider', 'origin', 'person' · positions at most
//   12 · not formation is present · amendment.entrenched contains 'claims' · some bodies.*.of contains 'steward'.
//
// The language is closed and decidable on every document: a requirement that reads is true or false of a charter, and says where it
// fails. It reads the charter as written, so that it can ask of parts no fold reads, and of parts later decisions add.
//
// What reads a state (the examination of a petition, the register of groups formed within, the certificate, the birth and the end of a
// group) is the chronicle's (thesmos/chronicle/chronicle.hpp).

#pragma once

#include <morphe/formal/bnf.hpp>
#include <symploke/jsonld/json.hpp>
#include <thesmos/kernel/kernel.hpp>

#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace thesmos::formation {

using Json = symploke::jsonld::Json;

// ---- The language of requirements ---------------------------------------------------------------------------------------------------

struct Clause {
  enum class Quantifier { plain, every, some, none };
  enum class Op { present, equal, one_of, contains, at_least, at_most, above, below };
  bool negated = false;
  Quantifier quantifier = Quantifier::plain;
  std::vector<std::string> path;  // each segment as it selects: a member's name, or "*"
  std::vector<bool> star;         // whether the segment is the star (a quoted '*' is a name)
  Op op = Op::present;
  std::vector<std::string> values;
  long long number = 0;
  std::string text;               // the clause as written
};

struct Requirement {
  std::string text;
  std::vector<Clause> clauses;  // a conjunction
  std::string error;            // empty when it reads
  bool ok() const { return error.empty(); }
};

namespace detail {
inline const morphe::formal::Bnf& requirement_grammar() {
  static const morphe::formal::Bnf bnf = morphe::formal::compile_bnf(R"bnf(
requirement ::= clause ( " and " clause )* ;
clause      ::= negation | statement ;
negation    ::= "not " statement ;
statement   ::= quantified | plain ;
quantified  ::= quantifier path " " test ;
quantifier  ::= "every " | "some " | "no " ;
plain       ::= path " " test ;
test        ::= present | equal | oneof | contains | compare ;
present     ::= "is present" ;
equal       ::= "is " value ;
oneof       ::= "is one of " value ( ", " value )* ;
contains    ::= "contains " value ;
compare     ::= op " " number ;
op          ::= "at least" | "at most" | "above" | "below" ;
path        ::= segment ( "." segment )* ;
segment     ::= star | name | quoted ;
star        ::= "*" ;
name        ::= [a-z0-9] [a-z0-9\-]* ;
quoted      ::= "'" _text "'" ;
value       ::= "'" _text "'" ;
_text       ::= [^']* ;
number      ::= [0-9]+ ;
)bnf");
  return bnf;
}
inline std::string unquoted(const std::string& v) { return v.size() >= 2 ? v.substr(1, v.size() - 2) : v; }
}  // namespace detail

// Reads a requirement; one that does not read keeps the reader's diagnosis.
inline Requirement read_requirement(std::string_view text) {
  Requirement r;
  r.text = std::string(text);
  const auto parsed = detail::requirement_grammar().parse(text);
  if (!parsed.accepted) {
    r.error = parsed.error;
    return r;
  }
  for (const morphe::formal::ParseNode* clause : parsed.tree.find_all("clause")) {
    Clause c;
    c.text = clause->text;
    c.negated = clause->find("negation") != nullptr;
    if (const auto* q = clause->find("quantifier"))
      c.quantifier = q->text == "every " ? Clause::Quantifier::every : q->text == "some " ? Clause::Quantifier::some : Clause::Quantifier::none;
    for (const auto* segment : clause->find("path")->find_all("segment")) {
      const morphe::formal::ParseNode& form = segment->children.front();
      std::string name = form.text;
      if (form.name == "quoted") name = detail::unquoted(name);
      else if (form.name == "name") std::replace(name.begin(), name.end(), '-', ' ');
      c.path.push_back(name);
      c.star.push_back(form.name == "star");
    }
    const morphe::formal::ParseNode& form = clause->find("test")->children.front();
    for (const auto* v : form.find_all("value")) c.values.push_back(detail::unquoted(v->text));
    using Op = Clause::Op;
    if (form.name == "present") c.op = Op::present;
    else if (form.name == "equal") c.op = Op::equal;
    else if (form.name == "oneof") c.op = Op::one_of;
    else if (form.name == "contains") c.op = Op::contains;
    else {
      const std::string op = form.find("op")->text;
      c.op = op == "at least" ? Op::at_least : op == "at most" ? Op::at_most : op == "above" ? Op::above : Op::below;
      const std::string digits = form.find("number")->text;
      if (digits.size() > 18) {
        r.error = "the number " + digits + " is too large";
        return r;
      }
      c.number = std::stoll(digits);
    }
    r.clauses.push_back(std::move(c));
  }
  return r;
}

namespace detail {
// A place a path selects: where it is, and its value, or null where an object lacks the member.
struct Selected {
  std::string place;
  const Json* value = nullptr;
};
inline void select(const Json* at, const std::string& place, const Clause& c, std::size_t k, std::vector<Selected>& out) {
  if (k == c.path.size()) {
    out.push_back({place, at});
    return;
  }
  auto below = [&](const std::string& name) { return place.empty() ? name : place + "." + name; };
  if (c.star[k]) {
    if (!at) return;
    if (at->is_object())
      for (const auto& [name, v] : at->members) select(&v, below(name), c, k + 1, out);
    else if (at->is_array())
      for (std::size_t i = 0; i < at->items.size(); i++) select(&at->items[i], below(std::to_string(i)), c, k + 1, out);
    return;
  }
  const std::string& name = c.path[k];
  const Json* next = nullptr;
  if (at && at->is_object()) next = at->get(name);
  else if (at && at->is_array() && !name.empty() && name.size() <= 9 && name.find_first_not_of("0123456789") == std::string::npos) {
    const std::size_t i = static_cast<std::size_t>(std::stoull(name));
    if (i < at->items.size()) next = &at->items[i];
  }
  select(next, below(name), c, k + 1, out);
}
// A value's text: a string's, true or false, a whole number in digits (any other number as written), null; a list or an object has none.
inline std::optional<std::string> text_of(const Json& v) {
  if (v.is_string()) return v.text;
  if (v.is_bool()) return std::string(v.truth ? "true" : "false");
  if (v.is_null()) return std::string("null");
  if (v.is_number()) {
    if (v.number == static_cast<double>(static_cast<long long>(v.number)) && v.number > -9e15 && v.number < 9e15) return std::to_string(static_cast<long long>(v.number));
    return v.lexical;
  }
  return std::nullopt;
}
inline bool passes(const Clause& c, const Json* v) {
  using Op = Clause::Op;
  if (c.op == Op::present) return v != nullptr;
  if (!v) return false;
  switch (c.op) {
    case Op::equal: {
      const auto t = text_of(*v);
      return t && *t == c.values.front();
    }
    case Op::one_of: {
      const auto t = text_of(*v);
      return t && std::find(c.values.begin(), c.values.end(), *t) != c.values.end();
    }
    case Op::contains:
      if (v->is_object()) return v->has(c.values.front());
      if (v->is_array())
        for (const Json& x : v->items)
          if (const auto t = text_of(x); t && *t == c.values.front()) return true;
      return false;
    default: {
      double x = 0;
      if (v->is_number()) x = v->number;
      else if (v->is_array()) x = static_cast<double>(v->items.size());
      else if (v->is_object()) x = static_cast<double>(v->members.size());
      else return false;
      const double n = static_cast<double>(c.number);
      return c.op == Op::at_least ? x >= n : c.op == Op::at_most ? x <= n : c.op == Op::above ? x > n : x < n;
    }
  }
}
}  // namespace detail

// Where a requirement fails on a document: the clause and a place that shows it; nothing failed when it holds.
struct Failure {
  bool failed = false;
  std::string clause, place;
};
inline Failure failure(const Requirement& r, const Json& doc) {
  if (!r.ok()) return {true, r.text, "it does not read: " + r.error};
  for (const Clause& c : r.clauses) {
    std::vector<detail::Selected> selected;
    detail::select(&doc, {}, c, 0, selected);
    using Q = Clause::Quantifier;
    bool truth = false;
    std::string place;
    if (c.quantifier == Q::some || c.quantifier == Q::none) {
      for (const auto& x : selected)
        if (detail::passes(c, x.value)) {
          truth = true, place = x.place;
          break;
        }
      if (c.quantifier == Q::none) truth = !truth;
    } else {
      truth = c.quantifier == Q::every || !selected.empty();
      for (const auto& x : selected)
        if (!detail::passes(c, x.value)) {
          truth = false, place = x.place;
          break;
        }
    }
    if (c.negated) truth = !truth;
    if (!truth) return {true, c.text, place};
  }
  return {};
}
inline bool holds(const Requirement& r, const Json& doc) { return !failure(r, doc).failed; }
// Why a requirement fails on a document, in words; empty when it holds.
inline std::string why(const Requirement& r, const Json& doc) {
  const Failure f = failure(r, doc);
  if (!f.failed) return {};
  if (!r.ok()) return "the requirement \"" + r.text + "\" does not read: " + r.error;
  return "the requirement \"" + r.text + "\" fails" + (r.clauses.size() > 1 ? " in \"" + f.clause + "\"" : std::string()) + (f.place.empty() ? std::string() : " at " + f.place);
}

// ---- Formation rules ------------------------------------------------------------------------------------------------------------------

// How many: at least and at most; greatest -1 for no bound.
struct Bound {
  long long least = 0, greatest = -1;
  bool admits(long long n) const { return n >= least && (greatest < 0 || n <= greatest); }
};

// A formation rule (Definition G6 of the design record of 2026-12-02): how a group of one kind is formed within the group that
// declares it.
struct Rule {
  std::string kind;
  // Who may found: anyone the group knows, any holder of a position, or the holders of the positions named; and how many at least.
  bool anyone = false, any_position = false;
  std::vector<std::string> founders;
  long long founders_least = 1;
  // The kinds of party among the first holders, each with its bounds, and the bounds of their number in all; a kind unnamed is
  // excluded where the members are declared.
  bool members_declared = false;
  std::map<kernel::Kind, Bound> members;
  Bound members_all;
  // How a petition is decided: "rule" (formation as of right when the examination passes), "office" (the office named, else the
  // registrar), or "decision" (a decision of a body of this group).
  std::string by = "rule";
  std::string office, decision;
  std::vector<Requirement> asks;  // what the draft charter is required to satisfy
  long long limit = -1;           // the greatest number of standing groups of the kind; -1: none
  long long term = -1;            // the turns of its own after which a group of the kind ends; -1: none
  // How far the requirements bind: "formation" (the draft alone), "amendments" (the group's later amendments too, the default), or
  // "descendants" (also every group formed within it, at any depth, and their amendments).
  std::string binding = "amendments";
  std::string note;  // what the kind is for, in words for persons
};

// The part "formation" of a charter.
struct Rules {
  bool declared = false;
  std::map<std::string, Rule> kinds;
  std::string registrar;  // the office that keeps the register of groups formed within: it decides petitions left to an office that
                          // names none, and enters the reports of their founding and of their end
  std::string review;     // the body that reviews a petition declined
  std::string term;       // the turns, or the tempo, within which a petition is decided; empty: none
  std::string silence;    // what follows an undecided petition past its term: "" (it is marked overdue), "review" (the review body
                          // decides in the office's place), "admitted" (it stands admitted where its examination passes)
  std::vector<std::string> unread;
};

inline const std::set<std::string>& bindings() {
  static const std::set<std::string> s = {"formation", "amendments", "descendants"};
  return s;
}
inline const std::set<std::string>& silences() {
  static const std::set<std::string> s = {"", "review", "admitted"};
  return s;
}

namespace detail {
inline std::string text(const Json* j) { return j && j->is_string() ? j->text : std::string(); }
inline std::optional<long long> whole(const Json* j) {
  if (!j || !j->is_number() || j->lexical.empty() || j->lexical.size() > 9 || j->lexical.find_first_not_of("0123456789") != std::string::npos) return std::nullopt;
  return std::stoll(j->lexical);
}
inline Bound bound(const Json& j, std::vector<std::string>& unread, const std::string& where) {
  Bound b;
  if (const auto n = whole(&j)) {  // a number alone: exactly so many
    b.least = b.greatest = *n;
    return b;
  }
  if (!j.is_object()) {
    unread.push_back(where + " is a number, or an object with \"at least\" and \"at most\"");
    return b;
  }
  for (const auto& [key, v] : j.members) {
    const auto n = whole(&v);
    if ((key != "at least" && key != "at most") || !n) unread.push_back(where + " reads \"at least\" and \"at most\", each a whole number");
    else (key == "at least" ? b.least : b.greatest) = *n;
  }
  if (b.greatest >= 0 && b.greatest < b.least) unread.push_back(where + " asks at least " + std::to_string(b.least) + " and at most " + std::to_string(b.greatest));
  return b;
}
}  // namespace detail

// Reads one formation rule from its written form.
inline Rule read_rule(const std::string& kind, const Json& x, std::vector<std::string>& unread) {
  using detail::text;
  Rule r;
  r.kind = kind;
  const std::string where = "the formation rule for " + kind;
  if (!x.is_object()) {
    unread.push_back(where + " is an object");
    return r;
  }
  for (const auto& [key, v] : x.members) {
    if (key == "founders") {
      const Json* who = v.is_object() ? v.get("who") : &v;
      if (v.is_object())
        for (const auto& [k, w] : v.members) {
          if (k == "at least") {
            if (const auto n = detail::whole(&w); n && *n >= 1) r.founders_least = *n;
            else unread.push_back(where + " asks a least number of founders that is no whole number of one or more");
          } else if (k != "who")
            unread.push_back(where + " reads of its founders \"who\" and \"at least\", not \"" + k + "\"");
        }
      if (who && who->is_string()) {
        if (who->text == "anyone") r.anyone = true;
        else if (who->text == "any position") r.any_position = true;
        else r.founders = {who->text};
      } else if (who && who->is_array()) {
        for (const Json& p : who->items) {
          if (p.is_string()) r.founders.push_back(p.text);
          else unread.push_back(where + " names its founders' positions as texts");
        }
      } else
        unread.push_back(where + " says who may found: \"anyone\", \"any position\", a position or a list of positions");
    } else if (key == "members") {
      r.members_declared = v.is_object();
      if (!v.is_object()) unread.push_back(where + " declares its members in an object, a kind of party to how many");
      else
        for (const auto& [k, w] : v.members) {
          if (k == "all") r.members_all = detail::bound(w, unread, where + ": the number of first holders");
          else if (const auto kk = kernel::kind_named(k)) r.members[*kk] = detail::bound(w, unread, where + ": the number of first holders of kind " + k);
          else unread.push_back(where + " names \"" + k + "\", which is no kind of party");
        }
    } else if (key == "by") {
      if (v.is_string() && (v.text == "rule" || v.text == "office")) r.by = v.text;
      else if (v.is_object() && v.members.size() == 1 && v.members.front().second.is_string() && (v.members.front().first == "office" || v.members.front().first == "decision")) {
        r.by = v.members.front().first;
        (r.by == "office" ? r.office : r.decision) = v.members.front().second.text;
      } else
        unread.push_back(where + " is decided \"by\" rule, by an office ({\"office\": position}, or \"office\" for the registrar) or by a decision ({\"decision\": name})");
    } else if (key == "requires") {
      if (!v.is_array()) unread.push_back(where + " lists what it requires");
      else
        for (const Json& q : v.items) {
          if (!q.is_string()) {
            unread.push_back(where + " states each requirement as a text");
            continue;
          }
          Requirement req = read_requirement(q.text);
          if (!req.ok()) unread.push_back(where + " requires \"" + q.text + "\", which does not read: " + req.error);
          r.asks.push_back(std::move(req));
        }
    } else if (key == "limit" || key == "term") {
      if (const auto n = detail::whole(&v); n && *n >= 1) (key == "limit" ? r.limit : r.term) = *n;
      else unread.push_back(where + " declares a " + key + " that is no whole number of one or more");
    } else if (key == "binding") {
      if (v.is_bool()) r.binding = v.truth ? "amendments" : "formation";
      else if (v.is_string() && bindings().count(v.text)) r.binding = v.text;
      else unread.push_back(where + " binds \"formation\", \"amendments\" or \"descendants\"");
    } else if (key == "note") {
      r.note = text(&v);
    } else
      unread.push_back(where + " has no clause \"" + key + "\"");
  }
  if (!r.anyone && !r.any_position && r.founders.empty() && !x.has("founders")) r.any_position = true;  // unsaid: any holder of a position may found
  return r;
}

// Reads the part "formation": {"registrar", "review", "term", "silence", "kinds": {"<kind>": {…}}}.
inline Rules read(const Json* part) {
  Rules out;
  if (!part) return out;
  out.declared = true;
  if (!part->is_object()) {
    out.unread.push_back("the part formation is an object");
    return out;
  }
  for (const auto& [key, v] : part->members) {
    if (key == "registrar" || key == "review" || key == "silence") {
      if (!v.is_string()) out.unread.push_back("the part formation names its " + key + " as a text");
      else (key == "registrar" ? out.registrar : key == "review" ? out.review : out.silence) = v.text;
    } else if (key == "term") {
      if (v.is_string()) out.term = v.text;
      else if (const auto n = detail::whole(&v)) out.term = std::to_string(*n);
      else out.unread.push_back("the part formation states its term as a whole number of turns or a tempo");
    } else if (key == "kinds") {
      if (!v.is_object()) out.unread.push_back("the part formation declares its kinds in an object");
      else
        for (const auto& [kind, x] : v.members) {
          if (kind.empty()) out.unread.push_back("a kind of group has a name");
          else out.kinds[kind] = read_rule(kind, x, out.unread);
        }
    } else
      out.unread.push_back("the part formation has no clause \"" + key + "\"");
  }
  if (!silences().count(out.silence)) out.unread.push_back("silence past the term is followed by \"review\" or \"admitted\", not \"" + out.silence + "\"");
  return out;
}

// The production a rule reads as (Definition G6): the kind, and each kind of party among its members with its bounds.
inline std::string production(const Rule& r) {
  std::string out = r.kind + " ->";
  if (!r.members_declared) return out + " any";
  for (const auto& [kind, b] : r.members)
    out += " " + std::string(kind == kernel::Kind::community ? "group" : kernel::word(kind)) + "{" + std::to_string(b.least) + "," + (b.greatest < 0 ? std::string("*") : std::to_string(b.greatest)) + "}";
  return out;
}

}  // namespace thesmos::formation
