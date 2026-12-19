#include "Packet_idtfgenerator.h"

#include <string.h>
#include <iomanip>
#include <sstream>
#include "buffer.h"

using namespace std;

static const unsigned int TF_TAG[3] = { 0xfeedc0de, 0xdecafbad, 0xf0f0f0f0};
static const int TF_MIN_WORDS = 8;   // header (4) + counter + 3 tags

Packet_idtfgenerator::Packet_idtfgenerator(subevtdata_ptr data)
  :Packet_w4 (data)
{
  is_decoded = 0;
  _broken = 0;
}


int Packet_idtfgenerator::decode_data()
{
  if (is_decoded) return 0;
  is_decoded = 1;

  int dlength = ( getLength()-4) - getPadding();

  unsigned int *SubeventData = (unsigned int *) &SubeventHdr->data;

  p_vector.reserve(dlength/TF_MIN_WORDS);

  int pos = 0;
  while ( pos < dlength)
    {
      unsigned int *d = &SubeventData[pos];

      // the event must fit, carry a sane length, and have the tags in place
      if ( pos + TF_MIN_WORDS > dlength
	   || d[0] < 4*TF_MIN_WORDS || d[0] % 4
	   || pos + (int) (d[0]/4) > dlength )
	{
	  _broken = 1;
	  break;
	}
      if ( d[5] != TF_TAG[0] || d[6] != TF_TAG[1] || d[7] != TF_TAG[2])
	{
	  _broken = 1;
	  break;
	}

      p_frame p;
      p.length_bytes = d[0];
      p.boardid      = d[1];
      p.ts           = d[3];
      p.ts <<=32;
      p.ts |= d[2];
      p.offset       = pos;
      p_vector.push_back(p);

      pos += d[0]/4;
    }

  return 0;
}

/////------------


int Packet_idtfgenerator::iValue(const int n, const int i)
{
  decode_data();

  if ( n < 0 || (unsigned int) n >= p_vector.size() || i < 0) return 0;

  auto &p = p_vector[n];
  if ( i >= (int) (p.length_bytes/4) - 4) return 0;

  unsigned int *SubeventData = (unsigned int *) &SubeventHdr->data;
  return SubeventData[p.offset + 4 + i];
}



int Packet_idtfgenerator::iValue(const int n, const char *what)
{
  decode_data();

  if ( strcmp(what,"NR_EVENTS") == 0  || strcmp(what,"NR_WF") == 0 )
    {
      return p_vector.size();
    }

  if ( strcmp(what,"BROKEN") == 0 )
    {
      return _broken;
    }

  if ( n < 0 || (unsigned int) n >= p_vector.size() ) return 0;

  if ( strcmp(what,"BOARDID") == 0 )
    {
      return p_vector[n].boardid;
    }

  if ( strcmp(what,"LENGTH") == 0 )
    {
      return p_vector[n].length_bytes;
    }

  return 0;
}



long long Packet_idtfgenerator::lValue(const int n, const char *what)
{
  decode_data();

  if ( n < 0 || (unsigned int) n >= p_vector.size() ) return 0;

  if ( strcmp(what,"TIMESTAMP") == 0 || strcmp(what,"BEAMCLK") == 0 )
    {
      return p_vector[n].ts;
    }

  return 0;
}



void Packet_idtfgenerator::dump(std::ostream &os)
{
  identify(os);

  decode_data();

  if ( _broken)
    {
      os << " ** corrupt packet **" << endl;
    }

  int nev = p_vector.size();

  os << " Number of Events: " << nev << endl;
  os << "  Event  BoardId  Counter        Timestamp   Delta-T  Tags" << endl;

  for ( int n = 0; n < nev; n++)
    {
      auto &p = p_vector[n];
      long long dt = 0;
      if ( n > 0) dt = p.ts - p_vector[n-1].ts;

      os << setw(7) << n
	 << setw(9) << p.boardid
	 << setw(9) << (unsigned int) iValue(n, 0)
	 << setw(17) << hex << p.ts << dec
	 << setw(10) << dt << " ";
      for ( int i = 1; i < 4; i++)
	{
	  os << " " << setw(8) << hex << (unsigned int) iValue(n, i) << dec;
	}
      // further data words of a longer event
      int nwords = p.length_bytes/4 - 4;
      for ( int i = 4; i < nwords; i++)
	{
	  os << " " << setw(8) << hex << (unsigned int) iValue(n, i) << dec;
	}
      os << endl;
    }
}

Packet_idtfgenerator::~Packet_idtfgenerator()
{
}
