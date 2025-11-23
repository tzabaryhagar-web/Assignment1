#include "MP3Track.h"
#include <iostream>
#include <cmath>
#include <algorithm>

MP3Track::MP3Track(const std::string& title, const std::vector<std::string>& artists, 
                   int duration, int bpm, int bitrate, bool has_tags)
    : AudioTrack(title, artists, duration, bpm), bitrate(bitrate), has_id3_tags(has_tags) {

    std::cout << "MP3Track created: " << bitrate << " kbps" << std::endl;
}

// ========== TODO: STUDENTS IMPLEMENT THESE VIRTUAL FUNCTIONS ==========

void MP3Track::load() {
    std::cout << "[MP3Track::load] Loading MP3: \"" << title
              << "\" at " << bitrate << " kbps...\n";
    // TODO: Implement MP3 loading with format-specific operations
    // NOTE: Use exactly 2 spaces before the arrow (→) character
    if (has_id3_tags) 
        std::cout << "  → Processing ID3 metadata (artist info, album art, etc.)...\n";  
    else
        std::cout << "  → No ID3 tags found.\n";

    std::cout << "  → Decoding MP3 frames...\n";
    std::cout << "  → Load complete.\n";
}

void MP3Track::analyze_beatgrid() {
     std::cout << "[MP3Track::analyze_beatgrid] Analyzing beat grid for: \"" << title << "\"\n";
    // TODO: Implement MP3-specific beat detection analysis
    // NOTE: Use exactly 2 spaces before each arrow (→) character
    long long beats_estimated = (duration_seconds / 60.0) *bpm;
    double precision_factor = bitrate / 320.0; // this simulates how compression artifacts affect beat detection accuracy
    std::cout << "  → Estimated beats: " <<beats_estimated;
    std::cout << "  → Compression precision factor: " <<precision_factor <<"\n";
}

double MP3Track::get_quality_score() const {
    // TODO: Implement comprehensive quality scoring
    // NOTE: This method does NOT print anything
    double quality_score = (static_cast<double> (bitrate) / 320.0) * 100.0; // calculate base score
    if (has_id3_tags) 
        quality_score = quality_score + 5.0;
    if (bitrate < 128)
         quality_score =  quality_score - 10.0;
    
    quality_score = std::max(0.0, quality_score); 
    quality_score = std::min(100.0, quality_score);

    return quality_score; // Replace with your implementation
}

PointerWrapper<AudioTrack> MP3Track::clone() const {
    // TODO: Implement polymorphic cloning
    MP3Track* new_track = new MP3Track(*this);
    return PointerWrapper<AudioTrack>(new_track); // Replace with your implementation
}