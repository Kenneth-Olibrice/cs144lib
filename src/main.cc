#include "util/file_descriptor.hh"
#include "imp/byte_stream.hh"

#include <string_view>

using namespace std;


int main () {
    

    ByteStream stream {100};
    stream.writer ().push ("I love CS144!\n");
    string_view msg = stream.reader ().peek ();
    
    FileDescriptor fd {1};
    fd.write (msg);
    stream.reader ().pop (stream.reader ().bytes_buffered ());
    fd.close ();


    return 0;
}