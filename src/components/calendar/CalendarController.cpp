#include "CalendarController.h"
#include <algorithm>

using namespace Pinetime::Controllers;

/**
 * Determines if the event `event1` should be placed before event `event2`
 * @param event1 The event to be inserted
 * @param event2 The comparison event
 * @return
 */
bool CalendarController::isBefore(CalendarEvent& event1, CalendarEvent& event2) {
  return event1.timestamp < event2.timestamp;
}


/**
 * Inserts a new event if enough space
 * @param event The event to insert
 * @return true if the operation succeeded (enough space), false otherwise
 */
bool CalendarController::addEvent(CalendarEvent& event) {
  auto it = calendarEvents.begin();

  while (it != calendarEvents.end() && isBefore(*it, event)) {
   ++it;
  }
  calendarEvents.insert(it, event);
  return true;
}

/**
 * Removes the event corresponding to the given id if found
 * @param id The id of the event to remove
 * @return true if the event is found, false otherwise
 */
bool CalendarController::deleteEvent(CalendarController::CalendarEvent::Id id) {
  auto matchId = [id](const CalendarEvent& event) { return event.id == id; };
  auto it = std::find_if(calendarEvents.begin(), calendarEvents.end(), matchId);

  if (it != calendarEvents.end()) {
    calendarEvents.erase(it);
    return true;
  }

  return false;
}

CalendarController::CalendarEventIterator CalendarController::begin() {
  return calendarEvents.begin();
}

CalendarController::CalendarEventIterator CalendarController::end() {
  return calendarEvents.end();
}

bool CalendarController::empty() const {
  return calendarEvents.empty();
}

unsigned int CalendarController::getCount() const {
  return calendarEvents.size();
}
