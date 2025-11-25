#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist) {}


DJLibraryService::~DJLibraryService() {
    for (AudioTrack* track : library) {
        delete track;
        track = nullptr;
    }
}


/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    //Todo: Implement buildLibrary method

    for (const SessionConfig::TrackInfo& info : library_tracks) {
        AudioTrack* new_track = nullptr;
        
        if (info.type == "MP3") {
            new_track = new MP3Track(
            info.title, 
            info.artists, 
            info.duration_seconds, 
            info.bpm, 
            info.extra_param1,      // bitrate
            (bool)info.extra_param2 // has_tags
            );
        } 
        else if (info.type == "WAV") {
            new_track = new WAVTrack(
            info.title, 
            info.artists, 
            info.duration_seconds, 
            info.bpm, 
            info.extra_param1,      // sample_rate
            info.extra_param2       // bit_depth
            );
        } 
        
        if (new_track) {
            library.push_back(new_track);
            if (info.type == "MP3") {
                std::cout << " - MP3: MP3Track created: " << info.extra_param1 << " kbps\n";
            } else if (info.type == "WAV") {
                std::cout << " - WAV: WAVTrack created: " << info.extra_param1 << " Hz/" << info.extra_param2 << " bit\n";
            }
        }
    }

    std::cout << "[INFO] Track Library Built" << library_tracks.size() << "track loaded\n";
    std::cout << "TODO: Implement DJLibraryService::buildLibrary method\n"<< library_tracks.size() << " tracks to be loaded into library.\n";
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    // Your implementation here
    return playlist;
}

/**
 * TODO: Implement findTrack method
 * 
 * HINT: Leverage Playlist's find_track method
 */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    // Your implementation here
    return playlist.find_track(track_title); // Placeholder
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) {
    // Your implementation here
    std::cout << "[INFO] Loading playlist:" << playlist_name << std::endl;
    this->playlist = Playlist(playlist_name);    
    for(int track_index : track_indices){

        if((track_index - 1) >= 0 && (size_t)(track_index -1) <= library.size()){
            AudioTrack* cloned_track = library[track_index - 1]->clone().release();
            
            if(!cloned_track) {
                std::cout << "[ERROR] cloned nullptr" << std::endl;
            }
            else {
                cloned_track->load();
                cloned_track->analyze_beatgrid();
                playlist.add_track(cloned_track);           
                std::cout << "Added" << cloned_track->get_title() << "to playlist" <<playlist_name <<std::endl;
            }    
        }
        else {
            std::cout << " [WARNING] Invalid track index:" << track_index << std::endl;
            continue;
        }
    }
     
    std::cout << "[INFO] Playlist loaded:" << playlist_name <<"(" << playlist.get_track_count()<< "tracks)" << std::endl;

    // For now, add a placeholder to fix the linker error
    // (void)playlist_name;  // Suppress unused parameter warning
    // (void)track_indices;  // Suppress unused parameter warning
}

/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    // Your implementation here
    std::vector<AudioTrack*> tracks = playlist.getTracks();
    std::vector<std::string> title_tracks;

    for(AudioTrack* track : tracks){
        if (track)
            title_tracks.push_back(track->get_title());
    }
    return title_tracks; // Placeholder
}
