#include <Geode/Geode.hpp>
#include <Geode/modify/SliderTouchLogic.hpp>

using namespace geode::prelude;

// Spins the slider thumb (the ball icon from the texture pack) while it is dragged.
class $modify(SpinningSliderTouchLogic, SliderTouchLogic) {
    void ccTouchMoved(CCTouch* touch, CCEvent* event) {
        // find the thumb among our children (avoids depending on member names)
        SliderThumb* thumb = nullptr;
        if (auto children = this->getChildren()) {
            for (auto child : CCArrayExt<CCNode*>(children)) {
                if (auto t = typeinfo_cast<SliderThumb*>(child)) {
                    thumb = t;
                    break;
                }
            }
        }

        float before = thumb ? thumb->getPositionX() + thumb->getPositionY() : 0.f;
        SliderTouchLogic::ccTouchMoved(touch, event);
        if (!thumb) return;

        float after = thumb->getPositionX() + thumb->getPositionY();
        auto speed = static_cast<float>(Mod::get()->getSettingValue<double>("spin-speed"));
        thumb->setRotation(thumb->getRotation() + (after - before) * speed);
    }
};
