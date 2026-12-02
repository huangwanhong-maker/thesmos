// The profile of a community: what a reader may know of it from its record without joining.
//
// A community publishes what an outsider needs to find it and judge whether to join: its mission, the parts of its constitution its
// policy of records makes public, its offices and their holders, its posted work, its admission policy, the holdings it makes public
// and the norms of access to them, its compacts, and its route for claims (decision 0006; the design record of 2026-11-27,
// "Communities That Agents Find, Join and Leave"). The public profile, read with no reader, is what a directory lists; read for a
// party, the profile shows also what that party's positions let it see. The purpose, the boundary rules and the route for claims
// are always shown (G8). The ground fixes no policy of what is public: each community declares its own.

#pragma once

#include <thesmos/chronicle/chronicle.hpp>

#include <map>
#include <set>
#include <string>
#include <vector>

namespace thesmos::chronicle {

struct Office {
  std::string position;
  std::vector<std::string> holders;
};

struct Posted {
  std::string kind;  // request (work asked for), offer (work offered, awaiting taking)
  std::string id, matter, by;
  long long turn = 0;
};

struct Profile {
  std::string name, purpose;
  // Decision 0014: the community's order, a label always shown beside its name, which registries read for search; and, when the part
  // "external" is shown, the registries it says it is listed in and its envoys as it writes them. None of it is read by the fold.
  std::string order;
  std::vector<std::string> listed_in;
  std::vector<constitutions::Envoy> envoys;
  std::set<std::string> reader_positions;           // the positions the reader holds (none for the public)
  std::set<std::string> shown, withheld;            // the parts of the constitution and of the state shown to the reader, and kept from it
  Constitution rules;                               // the constitution in force, of which the shown parts are read
  std::vector<Office> offices;                      // when "holders" is shown
  std::vector<Posted> work;                         // when "work" is shown: the requests in the record and the offers open
  std::vector<thesmos::holdings::Holding> holdings;  // when "holdings" is shown: those whose visibility the reader meets
  // Items, routes and rulings (decision 0011): the routes (always shown), the register of rulings when shown, and for each type of item
  // how many are open and how many of them are overdue, a mark every reader sees.
  std::vector<Ruling> rulings;
  std::map<std::string, std::pair<long long, long long>> items;  // type -> (open, overdue)
  // Posted work (decision 0012), when "work" is shown: each item with its kind, state, poster, due turn and overdue mark.
  struct PostedWork {
    std::string id, kind, state, poster, matter;
    long long posted = 0, due = -1;
    bool overdue = false;
  };
  std::vector<PostedWork> posted_work;
  // Legislation (decision 0016): the bills open and the statute book. Every reader sees that a bill is open or that an amendment was
  // adopted, with its title, level, decision, count and the parts it changes; the text of a change is shown only where every part it
  // changes is shown to the reader.
  struct Bill {
    std::string id, title, decision, level, author, change;
    std::vector<std::string> parts;
    long long opened = 0, ripe = 0, lapses = -1;  // the turn from which it may be adopted; the last turn at which it may be, or -1
    std::string favour, total;                    // the count so far, as exact rationals in text
    bool passing = false, by_patch = false;
    std::string fault;                            // why it could not be adopted as the charter now stands, or empty
    // Decision 0019: how many abstained and cast ballots as written; the quorum asked and the turnout, as exact rationals in text; the
    // outcome an office attested, with its method and tally.
    long long abstained = 0, cast = 0;
    std::string quorum, present, members;
    std::string attested, method, tally;
  };
  std::vector<Bill> bills;
  std::vector<Enactment> enactments;  // each with the text of its change only where shown
  // Groups formed within (decision 0017), shown to every reader: the register, and each petition not yet closed with its examination,
  // so that a formation is decided in the open. What the group itself was formed within, and the turn at which it ends or ended.
  struct Group {
    std::string name, kind, status, by;
    long long turn = 0, term = -1;
  };
  std::vector<Group> groups;
  struct Asked {
    std::string id, kind, name, status, petitioner, decided_by, finding;
    long long opened = 0, due = -1, revisions = 0;
    bool overdue = false;
    std::vector<std::string> founders, awaiting, findings;
  };
  std::vector<Asked> petitions;
  std::string formed_within, formed_as;
  std::vector<std::string> lineage;
  long long ends = -1;
  // Continuity (decision 0018), shown to every reader: what waits for a power no party now has, with how it may be restored; and, when
  // "holders" is shown, who acts in a vacant office and which holders hold over past their term.
  std::vector<Stall> stalls;
  struct Acting {
    std::string position, party, how;  // how: "acting" (for a vacant office), "held over" (past its term), "caretaker"
  };
  std::vector<Acting> acting;
};

// The profile of a community for a reader (a party of the community or none, for the public).
inline Profile profile(const State& s, const std::string& reader = {}) {
  Profile p;
  p.name = s.rules.name, p.purpose = s.rules.purpose, p.rules = s.rules;
  if (!reader.empty())
    for (const auto& [key, since] : s.positions)
      if (key.first == reader) p.reader_positions.insert(key.second);
  for (const auto& part : constitutions::parts()) (thesmos::holdings::sees(constitutions::shown(s.rules, part), p.reader_positions) ? p.shown : p.withheld).insert(part);
  p.order = s.rules.order;
  if (p.shown.count("external")) p.listed_in = s.rules.listed_in, p.envoys = s.rules.envoys;
  if (p.shown.count("holders"))
    for (const auto& [position, kinds] : s.rules.positions) {
      Office o{position, {}};
      for (const auto& [key, since] : s.positions)
        if (key.second == position) o.holders.push_back(key.first);
      p.offices.push_back(o);
    }
  if (p.shown.count("work")) {
    for (const Act& a : s.acts)
      if (a.kind == "request" && !a.has("type") && !a.has("work")) p.work.push_back({"request", a.field("id"), a.field("matter"), a.author, a.turn});
    for (const auto& [id, c] : s.commitments)
      if (c.status == Status::conditional) p.work.push_back({"offer", id, c.matter, c.debtor, 0});
  }
  if (p.shown.count("holdings"))
    for (const auto& [id, h] : s.holdings)
      if (!h.withdrawn && thesmos::holdings::sees(h.visibility, p.reader_positions)) p.holdings.push_back(h);
  if (p.shown.count("rulings"))
    for (const auto& [id, r] : s.rulings) p.rulings.push_back(r);
  const long long now = reading_turn(s);
  if (p.shown.count("work"))
    for (const auto& [id, i] : s.work_items) {
      const std::string st = work_state(s, i, now);
      p.posted_work.push_back({id, i.kind, st, i.poster, i.matter, i.posted, i.due, i.due >= 0 && now > i.due && st != "accepted" && st != "withdrawn"});
    }
  for (const auto& [id, i] : s.items)
    if (i.status == "open") {
      auto& n = p.items[i.type];
      n.first++, n.second += overdue(i, now);
    }
  // Legislation (decision 0016).
  auto text_shown = [&](const std::vector<std::string>& parts) {
    for (const auto& part : parts)
      if (!thesmos::holdings::sees(constitutions::shown(s.rules, part), p.reader_positions)) return false;
    return !parts.empty();
  };
  for (const auto& [id, pr] : s.proposals) {
    if (pr.status != "open" || pr.change.empty() || constitutions::decides_at(s.rules, pr.decision) < 0) continue;
    Profile::Bill b;
    b.id = id, b.title = pr.title, b.decision = pr.decision, b.level = pr.level, b.author = pr.author, b.opened = pr.opened;
    b.by_patch = pr.change.count("patch") > 0;
    std::string text;
    if (pr.change.count("dissolve")) {  // decision 0017
      b.parts = {"dissolution"}, b.level = "constitutional";
      text = pr.change.at("dissolve");
    } else if (b.by_patch) {
      constitutions::Amended am;
      b.fault = detail::bill_fault(s, pr.change.at("patch"), pr.decision, id, am);
      b.parts = am.parts;
      if (!am.level.empty()) b.level = am.level;
      text = pr.change.at("patch");
    } else {
      Constitution next;
      constitutions::Change what;
      b.fault = detail::named_fault(s, pr.change, pr.decision, now, next, what);
      b.parts = what.parts;
      for (const auto& [k, v] : pr.change) text += (text.empty() ? "" : "; ") + k + " = " + v;
    }
    if (const auto d = s.rules.aggregation.find(pr.decision); d != s.rules.aggregation.end()) {
      b.ripe = pr.opened + constitutions::wait(s.rules, d->second.tempo);
      const auto unit = procedures::unit_named(d->second.count_by);
      const auto rule = procedures::read_rule(d->second.rule);
      if (unit && rule) {
        const procedures::Tally tally = procedures::decide(s.parties, pr.ballots(), *unit, *rule, d->second.weights);
        b.favour = tally.count.favour.str(), b.total = tally.count.total.str(), b.passing = tally.passed;
      }
    }
    b.lapses = lapses_after(s.rules, pr);
    b.abstained = static_cast<long long>(pr.abstained.size()), b.cast = static_cast<long long>(pr.cast.size());
    b.attested = pr.attested, b.method = pr.method, b.tally = pr.tally;
    if (const auto d = s.rules.aggregation.find(pr.decision); d != s.rules.aggregation.end()) {
      const auto [present, members] = detail::turnout(s, d->second, pr);
      b.present = present.str(), b.members = members.str();
      if (d->second.has_quorum) b.quorum = d->second.quorum.str();
      if (!d->second.attested_by.empty()) b.passing = pr.attested == "passed", b.method = b.method.empty() ? d->second.method : b.method;
    }
    if (text_shown(b.parts)) b.change = text;
    p.bills.push_back(std::move(b));
  }
  for (Enactment e : s.enactments) {
    if (!text_shown(e.parts)) e.change.clear();
    p.enactments.push_back(std::move(e));
  }
  // The formation of groups within (decision 0017).
  for (const auto& [name, f] : s.formed) p.groups.push_back({name, f.kind, f.status, f.by, f.turn, f.term});
  for (const auto& [id, q] : s.petitions) {
    const auto it = s.items.find(id);
    if (it == s.items.end()) continue;
    const Item& item = it->second;
    if (item.status != "open" && item.status != "returned" && item.status != "review") continue;
    Profile::Asked x;
    x.id = id, x.kind = q.kind, x.name = q.name, x.status = item.status, x.petitioner = item.author, x.finding = item.finding;
    x.opened = item.opened, x.due = item.due, x.revisions = q.revisions, x.overdue = item.due >= 0 && now > item.due, x.founders = founders(q);
    if (const auto r = s.rules.formation.kinds.find(q.kind); r != s.rules.formation.kinds.end())
      x.decided_by = item.status == "review" ? s.rules.formation.review
                     : r->second.by == "rule" ? std::string("rule")
                     : r->second.by == "office" ? (r->second.office.empty() ? s.rules.formation.registrar : r->second.office)
                                                : r->second.decision;
    const Examination ex = examine(s, item, q);
    x.findings = ex.findings, x.awaiting = ex.awaiting;
    p.petitions.push_back(std::move(x));
  }
  if (s.origin.formed) p.formed_within = s.origin.within, p.formed_as = s.origin.kind, p.lineage = s.origin.lineage;
  p.ends = ended_at(s);
  // Continuity (decision 0018).
  p.stalls = stalls(s, now);
  if (p.shown.count("holders")) {
    for (const auto& [position, b] : s.rules.boundary) {
      if (!b.if_vacant.empty() && s.vacant(position))
        for (const auto& [id, party] : s.parties.all())
          if (s.acts_in(id, position)) p.acting.push_back({position, id, "acting"});
      if (b.term > 0)
        for (const auto& [key, since] : s.positions)
          if (key.second == position && now > since + b.term) p.acting.push_back({position, key.first, "held over"});
    }
    for (const auto& [party, position] : s.caretakers) p.acting.push_back({position, party, "caretaker"});
  }
  return p;
}

}  // namespace thesmos::chronicle
