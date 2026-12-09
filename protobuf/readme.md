protobuf    
    1、编写.proto文件
    protoc --<language>_out=目标dir .proto文件
    2、protoc --cpp_out=. task_proto.proto
    3、会生成相关的.h和.cc文件
序列化   serializeTo<datatype>(string*) serializeAs<datatype>() const 
反序列化  parsefrom<datatype>

只有包头才需要做htonl和ntohl，protobuf是不需要的，因为他序列化之后就是一串字节串

