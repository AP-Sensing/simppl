#ifndef SIMPPL_DBUS_FILEDESCRIPTOR_H
#define SIMPPL_DBUS_FILEDESCRIPTOR_H


#include "simppl/serialization.h"

#include <unistd.h>
#include <functional>


namespace simppl
{

namespace dbus
{


/**
 * Wraps an owned or borrowed UNIX file descriptor.
 *
 * Copying an owned handle duplicates it; copying a borrowed handle does not
 * extend its lifetime. Moving transfers the handle and its ownership mode.
 */
class FileDescriptor
{
public:

   FileDescriptor();

   /**
    * RAII behaviour: destroys the fd by calling close on object destruction.
    */
   explicit
   FileDescriptor(int fd);

   /**
    * Non-RAII behaviour: keeps fd open on object destruction.
    */
   explicit
   FileDescriptor(std::reference_wrapper<int> fd);

   ~FileDescriptor();

   FileDescriptor(const FileDescriptor& rhs);
   FileDescriptor& operator=(const FileDescriptor& rhs);
   FileDescriptor& operator=(int fd);

   FileDescriptor(FileDescriptor&& rhs);
   FileDescriptor& operator=(FileDescriptor&& rhs);

   int native_handle() const;
   int release();

private:
   int fd_;
   int (*destructor_)(int);
};


template<>
struct detail::typecode_switch<FileDescriptor, void> { enum { value = DBUS_TYPE_UNIX_FD }; };

struct FileDescriptorCodec
{
   static
   void encode(DBusMessageIter& iter, const FileDescriptor& fd);

   static
   void decode(DBusMessageIter& iter, FileDescriptor& fd);

   static
   std::ostream& make_type_signature(std::ostream& os);
};


/**
 * Encodes a valid UNIX descriptor without taking ownership of the sender's
 * handle. Decoding into a default-constructed FileDescriptor adopts the
 * duplicate returned by libdbus; it stays open after the message is released.
 *
 * The sender and receiver hold distinct handles to the same open file
 * description. They share the file offset for seekable files; encoding and
 * decoding do not rewind it.
 */
template<>
struct Codec<FileDescriptor> : public FileDescriptorCodec {};


}   // namespace dbus

}   // namespace simppl


#endif   // SIMPPL_DBUS_FILEDESCRIPTOR_H
