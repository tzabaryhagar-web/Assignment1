#include "MixingEngineService.h"
#include <iostream>
#include <memory>


/**
 * TODO: Implement MixingEngineService constructor
 */
MixingEngineService::MixingEngineService()
    : decks(), active_deck(1), auto_sync(false), bpm_tolerance(0)
{
    // Your implementation here
    // Initialize deck pointers to nullptr
    decks[0] = nullptr;
    decks[1] = nullptr;
    std::cout<<"[MixingEngineService] Initialized with 2 empty decks.\n";
}

/**
 * TODO: Implement MixingEngineService destructor
 */
MixingEngineService::~MixingEngineService() {
    // Your implementation here
    std::cout<<"[MixingEngineService] Cleaning up decks...\n";
    active_deck = 0;
    bpm_tolerance = 0;
    auto_sync = false;
    if (decks[0] != nullptr){
        delete decks[0];
        decks[0] = nullptr;
    }
    if (decks[1] != nullptr){
        delete decks[1];
        decks[1] = nullptr;
    }
}


/**
 * TODO: Implement loadTrackToDeck method
 * @param track: Reference to the track to be loaded
 * @return: Index of the deck where track was loaded, or -1 on failure
 */
int MixingEngineService::loadTrackToDeck(const AudioTrack& track) {
    // Your implementation here
    std::cout<<"\n=== Loading Track to Deck ===\n";
    
    // insert first track
    if(decks[0] == nullptr && decks[1] == nullptr) {
        PointerWrapper<AudioTrack> wrapped_track(track.clone());

        if (!wrapped_track) {
            std::cerr << "[ERROR] Track: " << track.get_title() << " failed to clone\n";
            return -1;
        
        }
        decks[0] = wrapped_track.release();
        active_deck = 0;
    }

    else {
        PointerWrapper<AudioTrack> track_to_clone(track.clone());
        if (!track_to_clone) {
            std::cout<<"[ERROR] Track:" << track.get_title() << "failed to clone\n";
            return -1;
        }
        int target_deck = 1 - active_deck;
        std::cout<<"[Deck Switch] Target deck: " <<target_deck <<"\n";
        if(decks[target_deck]){
            delete decks[target_deck];
            decks[target_deck] = nullptr;
        }
        track_to_clone->load();
        track_to_clone->analyze_beatgrid();
        
        // section H + I
        if (decks[active_deck] != nullptr && auto_sync){
            if (can_mix_tracks(track_to_clone)){ // function from section 4
                decks[target_deck] = track_to_clone.release();
                std::cout << "[Load Complete] '" << decks[target_deck]->get_title() << "' is now loaded on deck "<< target_deck<< "\n";
            }
            // section J
            if (decks[active_deck] != nullptr) {
                std::cout<<"[Unload] Unloading previous deck" << decks[active_deck]->get_title() <<"\n";
                delete decks[active_deck];
                decks[active_deck] = nullptr;
            }
        }
        active_deck = target_deck;
        std::cout<<"[Active Deck] Switched to deck " << target_deck <<"\n";
        displayDeckStatus();
    }
    
    return active_deck; // Placeholder
}

/**
 * @brief Display current deck status
 */
void MixingEngineService::displayDeckStatus() const {
    std::cout << "\n=== Deck Status ===\n";
    for (size_t i = 0; i < 2; ++i) {
        if (decks[i])
            std::cout << "Deck " << i << ": " << decks[i]->get_title() << "\n";
        else
            std::cout << "Deck " << i << ": [EMPTY]\n";
    }
    std::cout << "Active Deck: " << active_deck << "\n";
    std::cout << "===================\n";
}

/**
 * TODO: Implement can_mix_tracks method
 * 
 * Check if two tracks can be mixed based on BPM difference.
 * 
 * @param track: Track to check for mixing compatibility
 * @return: true if BPM difference <= tolerance, false otherwise
 */
bool MixingEngineService::can_mix_tracks(const PointerWrapper<AudioTrack>& track) const {
    // Your implementation here
    if(decks[active_deck] == nullptr)
        return false;

    if(track.get() == nullptr)
        return false;

    int bpm_active_track = decks[active_deck]->get_bpm();
    int bpm_new_track = track->get_bpm();

    int bpm_difference = std::abs(bpm_active_track - bpm_new_track);

    if (bpm_difference <= bpm_tolerance)
        return true;

    return false; // Placeholder
}

/**
 * TODO: Implement sync_bpm method
 * @param track: Track to synchronize with active deck
 */
void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const {
    // Your implementation here
    if (decks[active_deck] != nullptr && track) {
        int track_bpm = track->get_bpm();
        int avg_bpm = (decks[active_deck]->get_bpm() + track_bpm) / 2;
        track->set_bpm(avg_bpm);
        std::cout << "[Sync BPM] Syncing BPM from " << decks[active_deck]->get_title() << "to" << track->get_title() << "\n";
    }
}
