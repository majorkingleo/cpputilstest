#include <math.h>
#include <iostream>
#include <string.h>
#include <stdio.h>
#include <arg.h>
#include <set>

#include "static_format.h"
#include <ColoredOutput.h>
#include <OutDebug.h>
#include <ColBuilder.h>
#include <string_utils.h>

using namespace Tools;

static ColoredOutput colored_output;

#define TEST( a, b ) \
 do { \
   idx++; \
   if( !these_testcases_only.empty() && !these_testcases_only.count( idx ) ) { \
     break; \
   } \
   aa = a; \
   b; \
   bb = buffer; \
   const bool ok = (aa == bb); \
   col.addColData( COL_IDX, format( "% 2d", idx ) ); \
   col.addColData( COL_TEST, #a ); \
   col.addColData( COL_RESULT, aa ); \
   col.addColData( COL_EXPECTED, bb ); \
   if( ok ) { \
     col.addColData( COL_TEST_RES, colored_output.color_output( colored_output.GREEN, "succeeded" ) ); \
   } else { \
     col.addColData( COL_TEST_RES, colored_output.color_output( colored_output.RED, "failed" ) ); \
     something_failed = true; \
   } \
 } while(0)

int main( int argc, char **argv )
{

	Arg::Arg arg( argc, argv );
	arg.addPrefix( "-" );
	arg.addPrefix( "--" );

	Arg::OptionChain oc_info;
	arg.addChainR(&oc_info);
	oc_info.setMinMatch(1);
	oc_info.setContinueOnMatch( false );
	oc_info.setContinueOnFail( true );

	Arg::FlagOption o_help( "help" );
	o_help.setDescription( "Show this page" );
	oc_info.addOptionR( &o_help );

	Arg::FlagOption o_debug("d");
	o_debug.addName( "debug" );
	o_debug.setDescription("print debugging messages");
	o_debug.setRequired(false);
	arg.addOptionR( &o_debug );

  Arg::IntOption o_testcase("t");
  o_testcase.addName( "testcase" );
  o_testcase.setDescription("run testcase 37 38 ...");
  o_testcase.setRequired(false);
  arg.addOptionR( &o_testcase );

	if( !arg.parse() )
	{
		std::cout << arg.getHelp(5,20,30, 80 ) << std::endl;
		return 1;
	}

	if( o_debug.getState() )
	{
		Tools::x_debug = new OutDebug();
	}

	if( o_help.getState() ) {
		std::cout << arg.getHelp(5,20,30, 80 ) << std::endl;
		return 1;
	}

 // minimal_init( argc, argv, "", false, true );

  char buffer[250];
  std::string aa, bb;
  ColBuilder col;

  const int COL_IDX      = col.addCol( "Idx" );
  const int COL_TEST     = col.addCol( "Test" );
  const int COL_RESULT   = col.addCol( "Result" );
  const int COL_EXPECTED = col.addCol( "Expected" );
  const int COL_TEST_RES = col.addCol( "Test Result" );

  unsigned idx = 0;
  bool something_failed = false;
  std::set<int> these_testcases_only;

  for( auto & v : *o_testcase.getValues() ) {
    these_testcases_only.insert(s2x<int>(v,0));
  }

  std::cout << static_format<20>("% 10s", "HALLO" ) << std::endl;


#if 1
#if __cpp_exceptions > 0
  try {
#endif
      TEST( (static_format<20>( "%s", "String" )), 				sprintf( buffer, "%s", "String" ));
      TEST( (static_format<20> ("%d", 155 )),                      sprintf( buffer, "%d", 155 ));
      TEST( (static_format<20> ("%f", 155.1 )),                    sprintf( buffer, "%f", 155.1 ) );
      TEST( (static_format<20> ("%f", (double) 155.1 )) ,          sprintf( buffer, "%f", (double) 155.1 ) );
      TEST( (static_format<20> ("%x", 1515 )),                     sprintf( buffer, "%x", 1515 ) );
      TEST( (static_format<20> ("%X", 1515 )),                     sprintf( buffer, "%X", 1515 ) );
      TEST( (static_format<20> ("%05d", 3 )),                      sprintf( buffer, "%05d", 3 ) );
      TEST( (static_format<20> ("%05.f", 3.32 )),                  sprintf( buffer, "%05.f", 3.32 ) );
      TEST( (static_format<20> ("%#5x", 1515 )),                   sprintf( buffer, "%#5x", 1515 ) );
      TEST( (static_format<20> ("%#5X", 1515 )),                   sprintf( buffer, "%#5X", 1515 ) );
      TEST( (static_format<20> ("%0*2$d", 1515, 6 )),              sprintf( buffer, "%0*2$d", 1515, 6 ) );
      TEST( (static_format<20> ("%0*d", 6, 1515 )),                sprintf( buffer, "%0*d", 6, 1515 ) );
      TEST( (static_format<20> ("%*d", 6, 1515 )),                 sprintf( buffer, "%*d", 6, 1515 ) );
      TEST( (static_format<20> ("%2$*1$d", 6, 1515 )),             sprintf( buffer, "%2$*1$d", 6, 1515 ) );
      TEST( (static_format<20> ("%2$d%1$d", 6, 1515 )),            sprintf( buffer, "%2$d%1$d", 6, 1515 ) );
      TEST( (static_format<20> ("%.*f", 6, 32.32 )),               sprintf( buffer, "%.*f", 6, 32.32 ) );
      TEST( (static_format<20> ("%.*2$f", 15.15, 5 )),             sprintf( buffer, "%.*2$f", 15.15, 5 ) );
      TEST( (static_format<20> ("%.*f", 5, 15.15 )),               sprintf( buffer, "%.*f", 5, 15.15 ) );
      TEST( (static_format<20> ("%.3s", "HALLO" )),                sprintf( buffer, "%.3s", "HALLO" ) );
      TEST( (static_format<20> ("pi = %.5f", 4 * atan(1.0))),      sprintf( buffer, "pi = %.5f", 4 * atan(1.0)) );
      TEST( (static_format<20>( "%*d-%*d-%*d", 1, 3, 2, 4, 5, 6)), sprintf( buffer, "%*d-%*d-%*d", 1, 3, 2, 4, 5, 6) );
      TEST( (static_format<20>( "[%#8.3x]", 0x42 )),               sprintf( buffer, "[%#8.3x]", 0x42 ) );
      TEST( (static_format<20>( "[%#08x]", 0x42 )),                sprintf( buffer, "[%#08x]", 0x42 ) );
      TEST( (static_format<20>( "[%#8.3o]", 0x42 )),               sprintf( buffer, "[%#8.3o]", 0x42 ) );
      TEST( (static_format<20>( "[%#08o]", 0x42 )),                sprintf( buffer, "[%#08o]", 0x42 ) );
      TEST( (static_format<20>( "[%-#08x]", 0x42 )),               sprintf( buffer, "[%-#08x]", 0x42 ) );
      TEST( (static_format<20>( "[%-#08o]", 0x42 )),               sprintf( buffer, "[%-#08o]", 0x42 ) );

      TEST( (static_format<20>( "%2$s %1$s", "A", "B" )),          sprintf( buffer, "%2$s %1$s", "A", "B" ) );
      TEST( (static_format<20>( "[%]", "A" )),                     sprintf( buffer, "[%]", "A" ) );
      TEST( (static_format<20>( "%", "A" )),                       sprintf( buffer, "%", "A" ) );

      TEST( (static_format<20>( "%03d", (unsigned char)35 )),      sprintf( buffer, "%03d", (unsigned char)35 ) );
      TEST( (static_format<20>( "%03d", (char)35 )),               sprintf( buffer, "%03d", (char)35 ) );
      TEST( (static_format<20>( "%.3d", 35 )),                     sprintf( buffer, "%.3d", 35 ) );
      TEST( (static_format<20>( "%.3d", 12345 )),                  sprintf( buffer, "%.3d", 12345 ) );
      TEST( (static_format<20>( "%c", 35 )),                       sprintf( buffer, "%c", 35 ) );
      TEST( (static_format<20>( "%c", (unsigned int)35 )),         sprintf( buffer, "%c", (unsigned int)35 ) );
      TEST( (static_format<20>( "%c", (long)35 )),                 sprintf( buffer, "%c", (long)35 ) );
      TEST( (static_format<20>( "%c", (unsigned long)35 )),        sprintf( buffer, "%c", (unsigned long)35 ) );
      TEST( (static_format<20>( "%c", (short)35 )),                sprintf( buffer, "%c", (short)35 ) );
      TEST( (static_format<20>( "%c", (unsigned short)35 )),       sprintf( buffer, "%c", (unsigned short)35 ) );
      TEST( (static_format<20>( "% 4.0f%%", (float)23.5 )),  	   sprintf( buffer, "% 4.0f%%", (float)23.5 ) );
      TEST( (static_format<20>( "% 9d", 51 )), 	  				   sprintf( buffer, "% 9d", 51 ) );
      TEST( (static_format<20>("% 10s", "HALLO" )),                sprintf( buffer, "% 10s", "HALLO" ) );
      TEST( (static_format<20>("%-10s", "HALLO" )),                sprintf( buffer, "%-10s", "HALLO" ) );

      std::cout << col.toString() << std::endl;

      if( something_failed ) {
        std::cout << "Complete result: " << colored_output.color_output( colored_output.RED, "FAILED!!" ) << std::endl;
      } else {
        std::cout << "Complete result: " << colored_output.color_output( colored_output.GREEN, "succeeded" ) << std::endl;
      }

#if __cpp_exceptions > 0
  } catch( std::exception & error ) {
    std::cerr << format( "Error: %s\n", error.what() );
  }
#endif
#endif
  return 0;
}
