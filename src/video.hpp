#pragma once

#include <vector>
#include <string>
#include <cstdio>

#include "SFML/System/Vector2.hpp"
#include "SFML/Graphics/Image.hpp"

#include "../Utilities/log.hpp"
/*
The goal of this file is to create a video using the renered output of sfml
To do this, we will call ffmpeg using the system command and pipe the frame data into ffmpeg

Important FFmpeg Global Flags
-y   overwrite file
-r   framerate
-s   size
-f rawvideo
-loglevel verbose
-pix_fmt

Important FFmpeg Input Flags
-i   input file
-    pipe stdout as input

Important FFmpeg Output Flags
-c   codec
-c:v video codec
-c:a audio codec
-b:v bitrate for video
*/

class Video{
    public:
        Video(){
            m_size = {0,0};
            m_fps = 0;
            m_name = "output.mp4";
        }

        void set_size(sf::Vector2u size){
            m_size = size;
        }

        void set_fps(int fps){
            m_fps = fps;
        }

        void set_name(const std::string& name){
            m_name = name;
        }

        void pipe_open(){
            std::string global = "ffmpeg -loglevel quiet -y -f rawvideo -vcodec rawvideo -pix_fmt rgba ";
            std::string size = "-s " + std::to_string(m_size.x) + "x" + std::to_string(m_size.y) + " ";
            std::string fps = "-r " + std::to_string(m_fps) + " ";
            std::string input = "-i pipe:0 ";
            std::string output = "-c:v libx264 -pix_fmt yuv420p ";
            std::string name = m_name; 
            std::string cmd = global + size + fps + input + output + name;
            LOG_DEBUG("Open pipe using command: " + cmd);
            m_pipe = popen(cmd.c_str(), "wb");
        }

        void pipe_frame(const std::vector<char>& vec){
            if(m_pipe) {
                fwrite(vec.data(), sizeof(char), vec.size(), m_pipe);
                fflush(m_pipe);
            }
            else{
                LOG_ERROR("Unable to access pipe to ffmpeg");
            }
        }

        void pipe_frame(const sf::Image& img){
            if(m_pipe) {
                const sf::Uint8* data = img.getPixelsPtr();
                const sf::Vector2u& size = img.getSize();
                fwrite(data, sizeof(sf::Color), size.x*size.y, m_pipe);
                fflush(m_pipe);
            }
            else{
                LOG_ERROR("Unable to access pipe to ffmpeg");
            }
        }

        void pipe_close(){
            pclose(m_pipe);
        }

    private:
        FILE* m_pipe;
        std::string m_name;
        sf::Vector2u m_size;
        int m_fps;
};