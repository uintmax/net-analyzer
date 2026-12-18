#ifndef NET_ANALYZER_UI_H
#define NET_ANALYZER_UI_H

#include <span>
#include "IpcProtocol.h"

#include "EventTable.h"
#include "StatusBar.h"
#include "EventPlot.h"

class Ui {
public:
  void draw(std::span<const ipc::CallEvent> events);
private:
  EventTable event_table;
  StatusBar status_bar;
  EventPlot event_plot;

};


#endif //NET_ANALYZER_UI_H
