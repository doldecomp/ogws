#ifndef RP_CONFIG_H
#define RP_CONFIG_H

// Debug configuration enables assertions
#if defined(RP_DEBUG)
#define RP_FEATURE_ASSERT

// Release configuration enables assertions
#elif defined(RP_RELEASE)
#define RP_FEATURE_ASSERT

// Product configuration disables everything
#elif defined(RP_PRODUCT)

#else
#error Please define either RP_DEBUG, RP_RELEASE, or RP_PRODUCT!
#endif

#endif
