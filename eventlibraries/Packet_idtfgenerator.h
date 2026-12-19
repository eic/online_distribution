#ifndef __PACKET_IDTFGENERATOR_H__
#define __PACKET_IDTFGENERATOR_H__

#include "Packet_A.h"
#include <cstdint>
#include <vector>

// Decoder for packet format 320, the Zybo/DAM firmware event format, written by
// the tf_plugin devices (device_tf_dam with the boards, device_tf in software).
//
// A packet holds N firmware events back to back. Each event carries its own
// length; today's firmware sends 8 words (32 bytes):
//
//   word 0     length in bytes (32)
//   word 1     board id
//   word 2,3   timestamp, 125 MHz ticks, low word first
//   word 4     event counter (= trigger number; a dropped trigger leaves a gap)
//   word 5-7   tags 0xFEEDC0DE 0xDECAFBAD 0xF0F0F0F0
//
// A later firmware with more data words makes the events longer; the extra
// words follow the tags.

#ifndef __CINT__
class WINDOWSEXPORT Packet_idtfgenerator : public Packet_w4 {
#else
class  Packet_idtfgenerator : public Packet_w4 {
#endif

public:
  Packet_idtfgenerator( subevtdata_ptr);
  ~Packet_idtfgenerator();

  void  dump ( OSTREAM& os = COUT);

  // "what" is one of:
  // "NR_EVENTS"   - number of firmware events in this packet (n ignored)
  //                 ("NR_WF" is the same, the old name)
  // "BOARDID"     - board id of event n
  // "LENGTH"      - length in bytes of event n
  // "BROKEN"      - 1 if the packet is corrupt (n ignored)

  int    iValue(const int n, const char *what);

  // "TIMESTAMP"   - the 64 bit timestamp of event n, in 125 MHz ticks
  //                 ("BEAMCLK" is the same, the old name)
  long long lValue(const int n, const char *what);

  // the data words of event n, from word 4 on:
  // i = 0 is the event counter, 1..3 the tags, and any further data words
  // of a longer event follow (i < LENGTH/4 - 4)
  int    iValue(const int n, const int i);


protected:

  int decode_data();
  int is_decoded;
  int _broken;

  struct p_frame
  {
    unsigned int length_bytes;
    unsigned int boardid;
    unsigned long long ts;     // 64b timestamp, 125 MHz
    int offset;                // where the event starts in the packet data, in words
  };

  std::vector<p_frame> p_vector;

};

#endif /* __PACKET_IDTFGENERATOR_H__ */
