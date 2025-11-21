#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/**
 * TODO: Implement loadTrackToCache method
 */
int DJControllerService::loadTrackToCache(AudioTrack& track) {
    // Your implementation here 
    if (cache.contains(track.get_title())) {
        cache.get(track.get_title());
        return 1;
    }
    else {
        PointerWrapper<AudioTrack> new_track = track.clone();
        AudioTrack* raw_pointer_track = new_track.release();
        if (!raw_pointer_track) {
            std::cout <<"[DJControllerService] Error: Track cloning failed for \n" << track.get_title();
            return 0;
        }
        raw_pointer_track->load();
        raw_pointer_track->analyze_beatgrid();

        PointerWrapper<AudioTrack> wrapped_track = PointerWrapper<AudioTrack>(raw_pointer_track);
        bool put_track = cache.put(std::move(wrapped_track));
        if (put_track) {
            return -1;
        }
    }
    return 0; // Placeholder
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}
//implemented
void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/**
 * TODO: Implement getTrackFromCache method
 */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    // Your implementation here
    return cache.get(track_title);
    return nullptr; // Placeholder
}
